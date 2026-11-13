/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   loop_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: migueltolino <migueltolino@student.42.fr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/13 12:00:00 by migueltolino      #+#    #+#             */
/*   Updated: 2026/11/13 12:00:00 by migueltolino     ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

long	bonus_time(t_game *game)
{
	struct timeval	now;

	if (gettimeofday(&now, NULL) < 0)
		error_exit(game, "Could not read the animation clock");
	return (now.tv_sec * 1000L + now.tv_usec / 1000);
}

int	tick_bonus(t_game *game, long now)
{
	t_bonus	*bonus;
	int		dirty;

	bonus = game->bonus;
	dirty = 0;
	if (now < bonus->last_anim || now < bonus->last_patrol)
	{
		bonus->last_anim = now;
		bonus->last_patrol = now;
	}
	if (now - bonus->last_anim >= ANIM_MS)
	{
		bonus->last_anim = now;
		bonus->frame = (bonus->frame + 1) % ANIM_CYCLE;
		dirty = 1;
	}
	if (now - bonus->last_patrol >= PATROL_MS)
	{
		bonus->last_patrol = now;
		if (step_patrols(game))
			return (-1);
		dirty = 1;
	}
	return (dirty);
}

int	loop_bonus(t_game *game)
{
	int	state;

	state = tick_bonus(game, bonus_time(game));
	if (state < 0)
		lose_game(game);
	if (state > 0)
		render_game(game);
	return (0);
}
