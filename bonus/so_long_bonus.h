/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long_bonus.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: migueltolino <migueltolino@student.42.fr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/13 12:00:00 by migueltolino      #+#    #+#             */
/*   Updated: 2026/11/13 12:00:00 by migueltolino     ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_BONUS_H
# define SO_LONG_BONUS_H

# include "so_long.h"
# include <sys/time.h>

# define ANIM_MS 150
# define PATROL_MS 500
# define PLAYER_FRAMES 3
# define ENEMY_FRAMES 4
# define BONUS_IMAGES 7
# define ANIM_CYCLE 12

typedef struct s_enemy
{
	t_pos	pos;
	t_pos	dir;
}	t_enemy;

typedef struct s_bonus
{
	t_enemy	*enemies;
	int		count;
	t_img	images[BONUS_IMAGES];
	int		frame;
	long	last_anim;
	long	last_patrol;
}	t_bonus;

void	init_bonus(t_game *game, t_bonus *bonus);
void	parse_bonus_map(t_game *game, const char *path);
void	load_bonus_sprites(t_game *game);
int		enemy_at(t_game *game, int x, int y);
int		step_patrols(t_game *game);
int		tick_bonus(t_game *game, long now);
long	bonus_time(t_game *game);
int		loop_bonus(t_game *game);
void	lose_game(t_game *game);

#endif
