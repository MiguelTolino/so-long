/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: migueltolino <migueltolino@student.42.fr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/13 12:00:00 by migueltolino      #+#    #+#             */
/*   Updated: 2026/11/13 12:00:00 by migueltolino     ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static int	key_to_dir(int key, t_pos *dir)
{
	dir->x = 0;
	dir->y = 0;
	if (key == KEY_W || key == KEY_UP)
		dir->y = -1;
	else if (key == KEY_S || key == KEY_DOWN)
		dir->y = 1;
	else if (key == KEY_A || key == KEY_LEFT)
		dir->x = -1;
	else if (key == KEY_D || key == KEY_RIGHT)
		dir->x = 1;
	else
		return (0);
	return (1);
}

static int	handle_key(int keycode, t_game *game)
{
	t_pos	dir;

	if (keycode == KEY_ESC)
		close_game(game);
	if (key_to_dir(keycode, &dir) && move_player(game, dir.x, dir.y))
		render_game(game);
	return (0);
}

static int	handle_expose(t_game *game)
{
	render_game(game);
	return (0);
}

void	setup_hooks(t_game *game)
{
	mlx_hook(game->win, ON_KEYDOWN, 0, handle_key, game);
	mlx_hook(game->win, ON_EXPOSE, 0, handle_expose, game);
	mlx_hook(game->win, ON_DESTROY, 0, close_game, game);
}
