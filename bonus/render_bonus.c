/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: migueltolino <migueltolino@student.42.fr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/13 12:00:00 by migueltolino      #+#    #+#             */
/*   Updated: 2026/11/13 12:00:00 by migueltolino     ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

static void	draw_player(t_game *game, int px, int py)
{
	int	frame;

	frame = game->bonus->frame % PLAYER_FRAMES;
	draw_sprite(game, &game->bonus->images[frame], px, py);
}

static void	draw_tile(t_game *game, int x, int y)
{
	char	c;
	int		px;
	int		py;

	c = game->map.grid[y][x];
	px = x * game->tile;
	py = y * game->tile;
	if (c == '1')
		draw_sprite(game, &game->sprites[SPR_WALL], px, py);
	else
		draw_sprite(game, &game->sprites[SPR_FLOOR], px, py);
	if (c == 'C')
		draw_sprite(game, &game->sprites[SPR_ITEM], px, py);
	else if (c == 'E')
		draw_sprite(game, &game->sprites[SPR_EXIT], px, py);
	else if (c == 'P')
		draw_player(game, px, py);
}

static void	draw_moves(t_game *game)
{
	char	*num;
	char	*text;

	num = ft_itoa(game->moves);
	if (!num)
		return ;
	text = ft_strjoin("Moves: ", num);
	free(num);
	if (!text)
		return ;
	mlx_string_put(game->mlx, game->win, 11, 21, SHADOW_COLOR, text);
	mlx_string_put(game->mlx, game->win, 10, 20, TEXT_COLOR, text);
	free(text);
}

static void	draw_enemies(t_game *game)
{
	int		i;
	int		frame;
	t_pos	p;

	frame = PLAYER_FRAMES + game->bonus->frame % ENEMY_FRAMES;
	i = 0;
	while (i < game->bonus->count)
	{
		p = game->bonus->enemies[i++].pos;
		draw_sprite(game, &game->bonus->images[frame],
			p.x * game->tile, p.y * game->tile);
	}
}

void	render_game(t_game *game)
{
	int	x;
	int	y;

	y = 0;
	while (y < game->map.height)
	{
		x = 0;
		while (x < game->map.width)
		{
			draw_tile(game, x, y);
			x++;
		}
		y++;
	}
	draw_enemies(game);
	mlx_put_image_to_window(game->mlx, game->win, game->frame.ptr, 0, 0);
	draw_moves(game);
}
