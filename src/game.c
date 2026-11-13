/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: migueltolino <migueltolino@student.42.fr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/13 12:00:00 by migueltolino      #+#    #+#             */
/*   Updated: 2026/11/13 12:00:00 by migueltolino     ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	init_graphics(t_game *game)
{
	int	width;
	int	height;

	width = game->map.width * game->tile;
	height = game->map.height * game->tile;
	game->mlx = mlx_init();
	if (!game->mlx)
		error_exit(game, "Could not initialize MiniLibX");
	load_sprites(game);
	game->win = mlx_new_window(game->mlx, width, height, WIN_TITLE);
	if (!game->win)
		error_exit(game, "Could not create the window");
	game->frame.ptr = mlx_new_image(game->mlx, width, height);
	if (!game->frame.ptr)
		error_exit(game, "Could not create the frame buffer");
	game->frame.addr = mlx_get_data_addr(game->frame.ptr, &game->frame.bpp,
			&game->frame.line, &game->frame.endian);
}
