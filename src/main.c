/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: migueltolino <migueltolino@student.42.fr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/13 12:00:00 by migueltolino      #+#    #+#             */
/*   Updated: 2026/11/13 12:00:00 by migueltolino     ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	check_extension(t_game *game, char *path)
{
	size_t	len;

	len = ft_strlen(path);
	if (len <= 4 || ft_strncmp(path + len - 4, ".ber", 5) != 0)
		error_exit(game, "The map file must have the .ber extension");
}

int	main(int argc, char **argv)
{
	t_game	game;

	ft_bzero(&game, sizeof(game));
	if (argc != 2)
		error_exit(&game, "Usage: ./so_long <map.ber>");
	check_extension(&game, argv[1]);
	parse_map(&game, argv[1]);
	validate_map(&game);
	init_graphics(&game);
	setup_hooks(&game);
	render_game(&game);
	mlx_loop(game.mlx);
	return (0);
}
