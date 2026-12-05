/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: migueltolino <migueltolino@student.42.fr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/13 12:00:00 by migueltolino      #+#    #+#             */
/*   Updated: 2026/11/13 12:00:00 by migueltolino     ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	free_grid(t_map *map)
{
	int	i;

	i = 0;
	while (map->grid && map->grid[i])
	{
		free(map->grid[i]);
		i++;
	}
	free(map->grid);
	map->grid = NULL;
}

static void	destroy_images(t_game *game)
{
	int	i;

	i = 0;
	while (i < SPR_COUNT)
	{
		if (game->sprites[i].ptr)
			mlx_destroy_image(game->mlx, game->sprites[i].ptr);
		i++;
	}
	if (game->frame.ptr)
		mlx_destroy_image(game->mlx, game->frame.ptr);
}

void	cleanup(t_game *game)
{
	if (game->clear_extra)
		game->clear_extra(game);
	free_grid(&game->map);
	if (game->mlx)
	{
		destroy_images(game);
		if (game->win)
			mlx_destroy_window(game->mlx, game->win);
		mlx_destroy_display(game->mlx);
		free(game->mlx);
		game->mlx = NULL;
	}
}

int	close_game(t_game *game)
{
	cleanup(game);
	exit(EXIT_SUCCESS);
	return (0);
}
