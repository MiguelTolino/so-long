/* Headless bonus validation and deterministic gameplay checks. */
#include "so_long_bonus.h"
#include <stdio.h>
#include <string.h>

static int checks;
static int draws;
static int (*key_handler)(int, t_game *);
static int (*expose_handler)(t_game *);
static int (*destroy_handler)(t_game *);
static void *hook_data[18];

void test_setup_hooks(t_game *game);

int test_mlx_hook(void *win, int event, int mask, int (*fn)(), void *data)
{
	(void)win;
	(void)mask;
	if (event == ON_KEYDOWN)
		key_handler = (int (*)(int, t_game *))fn;
	else if (event == ON_EXPOSE)
		expose_handler = (int (*)(t_game *))fn;
	else if (event == ON_DESTROY)
		destroy_handler = (int (*)(t_game *))fn;
	hook_data[event] = data;
	return (0);
}

void test_render_game(t_game *game)
{
	(void)game;
	draws++;
}

static void check(int condition, const char *label)
{
	checks++;
	if (!condition)
	{
		fprintf(stderr, "FAIL: %s\n", label);
		exit(1);
	}
}

static void board(t_game *g, t_bonus *b, const char *map)
{
	init_bonus(g, b);
	g->map.grid = ft_split(map, '\n');
	check(g->map.grid != NULL, "allocate board");
	g->map.width = ft_strlen(g->map.grid[0]);
	while (g->map.grid[g->map.height])
		g->map.height++;
	validate_map(g);
	b->enemies = ft_calloc(2, sizeof(t_enemy));
	check(b->enemies != NULL, "allocate enemies");
}

static void enemy(t_bonus *b, int x, int y, int dx, int dy)
{
	t_enemy *e = &b->enemies[b->count++];
	e->pos = (t_pos){x, y};
	e->dir = (t_pos){dx, dy};
}

static void test_movement(void)
{
	t_game g;
	t_bonus b;

	board(&g, &b, "1111111\n1P0EC01\n1000001\n1111111");
	check(!move_player(&g, -1, 0) && g.moves == 0, "wall does not count");
	check(move_player(&g, 1, 0) && g.moves == 1, "successful move counts");
	check(!move_player(&g, 1, 0) && g.moves == 1, "exit stays blocked");
	move_player(&g, 0, 1);
	move_player(&g, 1, 0);
	move_player(&g, 1, 0);
	check(move_player(&g, 0, -1) && g.collectibles == 0, "collect item");
	check(g.map.grid[1][4] == 'P', "player replaces collected item");
	move_player(&g, 0, 1);
	check(g.map.grid[1][4] == '0', "collected item does not reappear");
	cleanup(&g);
}

static void test_patrols(void)
{
	t_game g;
	t_bonus b;

	board(&g, &b, "11111111\n1P000CE1\n10000001\n11111111");
	enemy(&b, 5, 2, 1, 0);
	check(!step_patrols(&g) && b.enemies[0].pos.x == 6, "patrol advances");
	check(!step_patrols(&g) && b.enemies[0].pos.x == 5
		&& b.enemies[0].dir.x == -1, "patrol reverses at wall");
	b.enemies[0].pos = (t_pos){5, 1};
	b.enemies[0].dir = (t_pos){1, 0};
	check(!step_patrols(&g) && b.enemies[0].pos.x == 4,
		"patrol reverses at exit");
	b.enemies[0].dir.x = 1;
	step_patrols(&g);
	check(g.map.grid[1][5] == 'C', "patrol preserves collectible underneath");
	b.enemies[0].pos = (t_pos){3, 2};
	enemy(&b, 4, 2, -1, 0);
	step_patrols(&g);
	check(b.enemies[0].pos.x == 2 && b.enemies[1].pos.x == 3,
		"enemies avoid overlapping");
	b.count = 1;
	b.enemies[0].pos = (t_pos){4, 2};
	b.enemies[0].dir = (t_pos){0, 1};
	check(!step_patrols(&g) && b.enemies[0].pos.y == 1,
		"vertical patrol reverses at wall");
	b.enemies[0].pos = (t_pos){1, 2};
	b.enemies[0].dir = (t_pos){0, -1};
	check(step_patrols(&g) == 1, "enemy entering player causes collision");
	cleanup(&g);
	board(&g, &b, "1111111\n1P0CE11\n1111111\n1110111\n1111111");
	enemy(&b, 3, 3, 1, 0);
	check(!step_patrols(&g) && b.enemies[0].pos.x == 3,
		"trapped enemy remains in place");
	cleanup(&g);
}

static void test_clock(void)
{
	t_game g;
	t_bonus b;
	int i;

	board(&g, &b, "11111111\n1P000CE1\n10000001\n11111111");
	enemy(&b, 3, 2, 1, 0);
	b.last_anim = 1000;
	b.last_patrol = 1000;
	check(!tick_bonus(&g, 1149) && b.frame == 0, "no early animation");
	check(tick_bonus(&g, 1150) == 1 && b.frame == 1, "animation interval");
	check(b.enemies[0].pos.x == 3 && g.moves == 0,
		"animation does not move actors or increment moves");
	tick_bonus(&g, 1499);
	check(b.enemies[0].pos.x == 3, "no early patrol");
	check(tick_bonus(&g, 1500) == 1 && b.enemies[0].pos.x == 4,
		"patrol interval");
	tick_bonus(&g, 1000000);
	check(b.enemies[0].pos.x == 5, "pause does not trigger movement burst");
	check(!tick_bonus(&g, 500) && b.last_anim == 500
		&& b.last_patrol == 500, "clock rollback resets deadlines");
	b.count = 0;
	b.frame = 0;
	for (i = 1; i <= 12; i++)
		tick_bonus(&g, 500 + i * ANIM_MS);
	check(b.frame == 0, "animation wraps all player and enemy frames");
	cleanup(&g);
}

static void test_keys(void)
{
	t_game g;
	t_bonus b;
	int keys[] = {KEY_RIGHT, KEY_DOWN, KEY_LEFT, KEY_UP,
		KEY_D, KEY_S, KEY_A, KEY_W};
	t_pos positions[] = {{2, 1}, {2, 2}, {1, 2}, {1, 1},
		{2, 1}, {2, 2}, {1, 2}, {1, 1}};
	int i;

	board(&g, &b, "1111111\n1P000E1\n100C001\n1000001\n1111111");
	test_setup_hooks(&g);
	check(key_handler && expose_handler && destroy_handler,
		"register key, expose and close handlers");
	check(hook_data[ON_KEYDOWN] == &g, "key hook receives game state");
	draws = 0;
	for (i = 0; i < 8; i++)
	{
		key_handler(keys[i], hook_data[ON_KEYDOWN]);
		check(g.player.x == positions[i].x && g.player.y == positions[i].y,
			"arrow/WASD maps to expected direction");
	}
	check(g.moves == 8 && draws == 8, "key movement updates count and render");
	key_handler(999, &g);
	key_handler(KEY_UP, &g);
	check(g.moves == 8 && draws == 8, "unknown key and wall do not redraw");
	expose_handler(&g);
	check(draws == 9, "expose redraws the window");
	cleanup(&g);
}

static void test_parser(void)
{
	t_game g;
	t_bonus b;

	init_bonus(&g, &b);
	parse_bonus_map(&g, "maps/bonus/valid/vertical.ber");
	check(b.count == 1 && b.enemies[0].dir.y == 1, "vertical patrol axis");
	check(g.map.grid[3][3] == '0', "enemy extracted from terrain");
	check(g.collectibles == 1, "enemy extraction preserves collectibles");
	cleanup(&g);
	check(b.enemies == NULL && b.count == 0, "bonus cleanup clears ownership");
	cleanup(&g);
	init_bonus(&g, &b);
	parse_bonus_map(&g, "maps/valid/minimal.ber");
	check(b.count == 0 && b.enemies == NULL, "normal maps work without enemies");
	check(tick_bonus(&g, ANIM_MS) == 1, "player animates without enemies");
	cleanup(&g);
}

static unsigned long frame_hash(t_game *g)
{
	unsigned long hash = 5381;
	int y;
	int x;

	for (y = 0; y < g->map.height * g->tile; y++)
		for (x = 0; x < g->map.width * g->tile * 4; x++)
			hash = hash * 33 + (unsigned char)g->frame.addr[y * g->frame.line + x];
	return (hash);
}

static void test_graphics(void)
{
	t_game g;
	t_bonus b;
	unsigned long hashes[ANIM_CYCLE];
	int scale;
	int i;
	int j;

	for (scale = 0; scale < 2; scale++)
	{
		init_bonus(&g, &b);
		parse_bonus_map(&g, "maps/bonus/valid/patrol.ber");
		if (scale)
			g.tile = MIN_TILE;
		init_graphics(&g);
		load_bonus_sprites(&g);
		for (i = 0; i < ANIM_CYCLE; i++)
		{
			b.frame = i;
			render_game(&g);
			hashes[i] = frame_hash(&g);
			for (j = 0; j < i; j++)
				check(hashes[j] != hashes[i], "distinct rendered animation frame");
		}
		cleanup(&g);
	}
	printf("%d graphics checks passed (50px and 8px tiles)\n", checks);
}

static int exit_graphics_loop(t_game *g)
{
	loop_bonus(g);
	puts("Graphics loop exited cleanly");
	close_game(g);
	return (0);
}

int main(int argc, char **argv)
{
	t_game g;
	t_bonus b;

	if (argc == 2 && !strcmp(argv[1], "--graphics-loop"))
	{
		init_bonus(&g, &b);
		parse_bonus_map(&g, "maps/bonus/valid/patrol.ber");
		init_graphics(&g);
		load_bonus_sprites(&g);
		setup_hooks(&g);
		render_game(&g);
		b.last_anim = bonus_time(&g);
		b.last_patrol = b.last_anim;
		mlx_loop_hook(g.mlx, exit_graphics_loop, &g);
		mlx_loop(g.mlx);
		return (2);
	}
	if (argc == 2 && !strcmp(argv[1], "--graphics"))
	{
		test_graphics();
		return (0);
	}
	if (argc == 2 && !strcmp(argv[1], "--logic"))
	{
		test_movement();
		test_patrols();
		test_clock();
		test_parser();
		test_keys();
		printf("%d gameplay checks passed\n", checks);
		return (0);
	}
	if (argc == 2 && (!strcmp(argv[1], "--player-loss")
		|| !strcmp(argv[1], "--patrol-loss")))
	{
		board(&g, &b, "1111111\n1P00CE1\n1111111");
		enemy(&b, 2, 1, -1, 0);
		if (!strcmp(argv[1], "--player-loss"))
			move_player(&g, 1, 0);
		else
			loop_bonus(&g);
		return (2);
	}
	if (argc == 2 && (!strcmp(argv[1], "--escape")
		|| !strcmp(argv[1], "--destroy")))
	{
		board(&g, &b, "11111\n1PCE1\n11111");
		test_setup_hooks(&g);
		if (!strcmp(argv[1], "--escape"))
			key_handler(KEY_ESC, &g);
		else
			destroy_handler(&g);
		return (2);
	}
	if (argc == 2 && !strcmp(argv[1], "--win"))
	{
		board(&g, &b, "11111\n1PCE1\n11111");
		move_player(&g, 1, 0);
		move_player(&g, 1, 0);
		return (2);
	}
	init_bonus(&g, &b);
	if (argc != 2)
		error_exit(&g, "Usage: check_bonus <map.ber>");
	parse_bonus_map(&g, argv[1]);
	cleanup(&g);
	return (0);
}
