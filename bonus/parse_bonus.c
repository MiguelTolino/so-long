/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: migueltolino <migueltolino@student.42.fr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/13 12:00:00 by migueltolino      #+#    #+#             */
/*   Updated: 2026/11/13 12:00:00 by migueltolino     ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

static int	count_enemies(t_map *map)
{
	int	x;
	int	y;
	int	count;

	count = 0;
	y = 0;
	while (y < map->height)
	{
		x = 0;
		while (x < map->width)
		{
			if (map->grid[y][x] == 'N')
				count++;
			x++;
		}
		y++;
	}
	return (count);
}

static void	set_enemy(t_game *game, int x, int y, int i)
{
	t_enemy	*enemy;

	enemy = &game->bonus->enemies[i];
	enemy->pos.x = x;
	enemy->pos.y = y;
	enemy->dir.x = 1;
	game->map.grid[y][x] = '0';
}

static void	extract_enemies(t_game *game)
{
	int	x;
	int	y;
	int	i;

	i = 0;
	y = 0;
	while (y < game->map.height)
	{
		x = 0;
		while (x < game->map.width)
		{
			if (game->map.grid[y][x] == 'N')
				set_enemy(game, x, y, i++);
			x++;
		}
		y++;
	}
}

static void	set_patrol_axes(t_game *game)
{
	int		i;
	t_pos	p;

	i = 0;
	while (i < game->bonus->count)
	{
		p = game->bonus->enemies[i].pos;
		if (game->map.grid[p.y][p.x - 1] == '1'
			&& game->map.grid[p.y][p.x + 1] == '1')
		{
			game->bonus->enemies[i].dir.x = 0;
			game->bonus->enemies[i].dir.y = 1;
		}
		i++;
	}
}

void	parse_bonus_map(t_game *game, const char *path)
{
	parse_map(game, path);
	game->bonus->count = count_enemies(&game->map);
	if (game->bonus->count > 0)
	{
		game->bonus->enemies = ft_calloc(game->bonus->count, sizeof(t_enemy));
		if (!game->bonus->enemies)
			error_exit(game, "Memory allocation failed");
	}
	extract_enemies(game);
	validate_map(game);
	set_patrol_axes(game);
}
