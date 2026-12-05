/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: migueltolino <migueltolino@student.42.fr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/13 12:00:00 by migueltolino      #+#    #+#             */
/*   Updated: 2026/11/13 12:00:00 by migueltolino     ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

static void	clear_bonus(t_game *game)
{
	int	i;

	i = 0;
	while (i < BONUS_IMAGES)
	{
		if (game->bonus->images[i].ptr)
			mlx_destroy_image(game->mlx, game->bonus->images[i].ptr);
		game->bonus->images[i].ptr = NULL;
		i++;
	}
	free(game->bonus->enemies);
	game->bonus->enemies = NULL;
	game->bonus->count = 0;
}

void	init_bonus(t_game *game, t_bonus *bonus)
{
	ft_bzero(game, sizeof(*game));
	ft_bzero(bonus, sizeof(*bonus));
	game->bonus = bonus;
	game->clear_extra = clear_bonus;
}

void	lose_game(t_game *game)
{
	ft_putendl_fd("Game over! An enemy caught you.", STDOUT_FILENO);
	close_game(game);
}
