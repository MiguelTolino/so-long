/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: migueltolino <migueltolino@student.42.fr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/13 12:00:00 by migueltolino      #+#    #+#             */
/*   Updated: 2026/11/13 12:00:00 by migueltolino     ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	check_content(t_game *game, char *content)
{
	size_t	len;

	len = ft_strlen(content);
	while (len > 0 && content[len - 1] == '\n')
		content[--len] = '\0';
	if (len == 0)
	{
		free(content);
		error_exit(game, "The map file is empty");
	}
	if (content[0] == '\n' || ft_strnstr(content, "\n\n", len))
	{
		free(content);
		error_exit(game, "The map contains an empty line");
	}
}

static void	set_dimensions(t_game *game)
{
	t_map	*map;

	map = &game->map;
	map->width = ft_strlen(map->grid[0]);
	map->height = 0;
	while (map->grid[map->height])
	{
		if ((int)ft_strlen(map->grid[map->height]) != map->width)
			error_exit(game, "The map is not rectangular");
		map->height++;
	}
}

void	parse_map(t_game *game, const char *path)
{
	char	*content;

	content = read_file(game, path);
	check_content(game, content);
	game->map.grid = ft_split(content, '\n');
	free(content);
	if (!game->map.grid)
		error_exit(game, "Memory allocation failed");
	set_dimensions(game);
}
