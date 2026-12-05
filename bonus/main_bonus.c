/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: migueltolino <migueltolino@student.42.fr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/13 12:00:00 by migueltolino      #+#    #+#             */
/*   Updated: 2026/11/13 12:00:00 by migueltolino     ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

static void	check_arguments(t_game *game, int argc, char **argv)
{
	size_t	len;

	if (argc != 2)
		error_exit(game, "Usage: ./so_long_bonus <map.ber>");
	len = ft_strlen(argv[1]);
	if (len <= 4 || ft_strncmp(argv[1] + len - 4, ".ber", 5) != 0)
		error_exit(game, "The map file must have the .ber extension");
}

int	main(int argc, char **argv)
{
	t_game	game;
	t_bonus	bonus;

	init_bonus(&game, &bonus);
	check_arguments(&game, argc, argv);
	parse_bonus_map(&game, argv[1]);
	init_graphics(&game);
	load_bonus_sprites(&game);
	setup_hooks(&game);
	render_game(&game);
	bonus.last_anim = bonus_time(&game);
	bonus.last_patrol = bonus.last_anim;
	mlx_loop_hook(game.mlx, loop_bonus, &game);
	mlx_loop(game.mlx);
	cleanup(&game);
	return (0);
}
