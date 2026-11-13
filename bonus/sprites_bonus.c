/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprites_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: migueltolino <migueltolino@student.42.fr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/13 12:00:00 by migueltolino      #+#    #+#             */
/*   Updated: 2026/11/13 12:00:00 by migueltolino     ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

static const char	*g_bonus_paths[BONUS_IMAGES] = {
	"sprites/player_01.xpm",
	"sprites/player_02.xpm",
	"sprites/player_03.xpm",
	"sprites/enemy_01.xpm",
	"sprites/enemy_02.xpm",
	"sprites/enemy_03.xpm",
	"sprites/enemy_04.xpm"
};

void	load_bonus_sprites(t_game *game)
{
	int		i;
	t_img	*img;

	i = 0;
	while (i < BONUS_IMAGES)
	{
		img = &game->bonus->images[i];
		img->ptr = mlx_xpm_file_to_image(game->mlx, (char *)g_bonus_paths[i],
				&img->width, &img->height);
		if (!img->ptr)
			error_exit(game, "Could not load a bonus sprite");
		img->addr = mlx_get_data_addr(img->ptr, &img->bpp, &img->line,
				&img->endian);
		i++;
	}
}
