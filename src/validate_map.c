/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_map.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: migueltolino <migueltolino@student.42.fr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/13 12:00:00 by migueltolino      #+#    #+#             */
/*   Updated: 2026/11/13 12:00:00 by migueltolino     ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	check_borders(t_game *game)
{
	t_map	*map;
	int		i;

	map = &game->map;
	i = 0;
	while (i < map->width)
	{
		if (map->grid[0][i] != '1' || map->grid[map->height - 1][i] != '1')
			error_exit(game, "The map is not surrounded by walls");
		i++;
	}
	i = 0;
	while (i < map->height)
	{
		if (map->grid[i][0] != '1' || map->grid[i][map->width - 1] != '1')
			error_exit(game, "The map is not surrounded by walls");
		i++;
	}
}

static void	count_tile(t_game *game, int x, int y, t_count *cnt)
{
	char	c;

	c = game->map.grid[y][x];
	if (c == 'P')
	{
		cnt->players++;
		game->player.x = x;
		game->player.y = y;
	}
	else if (c == 'E')
		cnt->exits++;
	else if (c == 'C')
		cnt->items++;
	else if (c != '0' && c != '1')
		error_exit(game, "The map contains an invalid character");
}

static void	count_tiles(t_game *game, t_count *cnt)
{
	int	x;
	int	y;

	y = 0;
	while (y < game->map.height)
	{
		x = 0;
		while (x < game->map.width)
		{
			count_tile(game, x, y, cnt);
			x++;
		}
		y++;
	}
}

static void	fit_tile_size(t_game *game)
{
	game->tile = TILE_SIZE;
	if (MAX_WIN_W / game->map.width < game->tile)
		game->tile = MAX_WIN_W / game->map.width;
	if (MAX_WIN_H / game->map.height < game->tile)
		game->tile = MAX_WIN_H / game->map.height;
	if (game->tile < MIN_TILE)
		error_exit(game, "The map is too large to be displayed");
}

void	validate_map(t_game *game)
{
	t_count	cnt;

	check_borders(game);
	ft_bzero(&cnt, sizeof(cnt));
	count_tiles(game, &cnt);
	if (cnt.players != 1)
		error_exit(game, "The map must have exactly one player (P)");
	if (cnt.exits != 1)
		error_exit(game, "The map must have exactly one exit (E)");
	if (cnt.items < 1)
		error_exit(game, "The map must have at least one collectible (C)");
	game->collectibles = cnt.items;
	fit_tile_size(game);
	check_path(game);
}
