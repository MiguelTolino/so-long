/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprites.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: migueltolino <migueltolino@student.42.fr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/13 12:00:00 by migueltolino      #+#    #+#             */
/*   Updated: 2026/11/13 12:00:00 by migueltolino     ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static const char	*g_paths[SPR_COUNT] = {
	PATH_FLOOR,
	PATH_WALL,
	PATH_ITEM,
	PATH_EXIT,
	PATH_PLAYER
};

static void	load_sprite(t_game *game, int i)
{
	t_img	*img;

	img = &game->sprites[i];
	img->ptr = mlx_xpm_file_to_image(game->mlx, (char *)g_paths[i],
			&img->width, &img->height);
	if (!img->ptr)
		error_exit(game, "Could not load a sprite (run from the project root)");
	img->addr = mlx_get_data_addr(img->ptr, &img->bpp, &img->line,
			&img->endian);
}

void	load_sprites(t_game *game)
{
	int	i;

	i = 0;
	while (i < SPR_COUNT)
	{
		load_sprite(game, i);
		i++;
	}
}
