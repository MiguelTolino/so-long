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
