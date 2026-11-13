/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   patrol_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: migueltolino <migueltolino@student.42.fr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/13 12:00:00 by migueltolino      #+#    #+#             */
/*   Updated: 2026/11/13 12:00:00 by migueltolino     ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

int	enemy_at(t_game *game, int x, int y)
{
	int	i;

	i = 0;
	while (i < game->bonus->count)
	{
		if (game->bonus->enemies[i].pos.x == x
			&& game->bonus->enemies[i].pos.y == y)
			return (1);
		i++;
	}
	return (0);
}

static int	can_patrol(t_game *game, t_enemy *enemy)
{
	int	x;
	int	y;

	x = enemy->pos.x + enemy->dir.x;
	y = enemy->pos.y + enemy->dir.y;
	if (game->map.grid[y][x] == '1' || game->map.grid[y][x] == 'E')
		return (0);
	return (!enemy_at(game, x, y));
}

int	step_patrols(t_game *game)
{
	int		i;
	t_enemy	*enemy;

	i = 0;
	while (i < game->bonus->count)
	{
		enemy = &game->bonus->enemies[i++];
		if (!can_patrol(game, enemy))
		{
			enemy->dir.x = -enemy->dir.x;
			enemy->dir.y = -enemy->dir.y;
		}
		if (can_patrol(game, enemy))
		{
			enemy->pos.x += enemy->dir.x;
			enemy->pos.y += enemy->dir.y;
		}
		if (enemy->pos.x == game->player.x && enemy->pos.y == game->player.y)
			return (1);
	}
	return (0);
}
