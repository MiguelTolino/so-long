/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   path_check.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: migueltolino <migueltolino@student.42.fr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/13 12:00:00 by migueltolino      #+#    #+#             */
/*   Updated: 2026/11/13 12:00:00 by migueltolino     ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	push(t_game *game, t_flood *flood, int x, int y)
{
	int	idx;

	idx = y * game->map.width + x;
	if (flood->seen[idx] || game->map.grid[y][x] == '1')
		return ;
	flood->seen[idx] = 1;
	if (game->map.grid[y][x] != 'E')
		flood->queue[flood->tail++] = idx;
}

static void	spread(t_game *game, t_flood *flood)
{
	int	x;
	int	y;

	while (flood->head < flood->tail)
	{
		x = flood->queue[flood->head] % game->map.width;
		y = flood->queue[flood->head] / game->map.width;
		flood->head++;
		push(game, flood, x + 1, y);
		push(game, flood, x - 1, y);
		push(game, flood, x, y + 1);
		push(game, flood, x, y - 1);
	}
}

static int	all_reachable(t_game *game, t_flood *flood)
{
	int		x;
	int		y;
	char	c;

	y = 0;
	while (y < game->map.height)
	{
		x = 0;
		while (x < game->map.width)
		{
			c = game->map.grid[y][x];
			if ((c == 'C' || c == 'E') && !flood->seen[y * game->map.width + x])
				return (0);
			x++;
		}
		y++;
	}
	return (1);
}

void	check_path(t_game *game)
{
	t_flood	flood;
	int		cells;
	int		ok;

	cells = game->map.width * game->map.height;
	flood.seen = ft_calloc(cells, sizeof(char));
	flood.queue = ft_calloc(cells, sizeof(int));
	flood.head = 0;
	flood.tail = 0;
	if (!flood.seen || !flood.queue)
	{
		free(flood.seen);
		free(flood.queue);
		error_exit(game, "Memory allocation failed");
	}
	push(game, &flood, game->player.x, game->player.y);
	spread(game, &flood);
	ok = all_reachable(game, &flood);
	free(flood.seen);
	free(flood.queue);
	if (!ok)
		error_exit(game, "The exit or a collectible cannot be reached");
}
