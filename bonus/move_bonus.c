/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: migueltolino <migueltolino@student.42.fr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/13 12:00:00 by migueltolino      #+#    #+#             */
/*   Updated: 2026/11/13 12:00:00 by migueltolino     ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

static void	print_moves(t_game *game, char *prefix)
{
	ft_putstr_fd(prefix, STDOUT_FILENO);
	ft_putnbr_fd(game->moves, STDOUT_FILENO);
	ft_putchar_fd('\n', STDOUT_FILENO);
}

int	move_player(t_game *game, int dx, int dy)
{
	int		x;
	int		y;
	char	dest;

	x = game->player.x + dx;
	y = game->player.y + dy;
	dest = game->map.grid[y][x];
	if (dest == '1' || (dest == 'E' && game->collectibles > 0))
		return (0);
	if (enemy_at(game, x, y))
		lose_game(game);
	if (dest == 'C')
		game->collectibles--;
	game->map.grid[game->player.y][game->player.x] = '0';
	game->map.grid[y][x] = 'P';
	game->player.x = x;
	game->player.y = y;
	game->moves++;
	if (dest == 'E')
	{
		print_moves(game, "You win! Total moves: ");
		close_game(game);
	}
	print_moves(game, "Moves: ");
	return (1);
}
