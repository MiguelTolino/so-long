/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_file.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: migueltolino <migueltolino@student.42.fr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/13 12:00:00 by migueltolino      #+#    #+#             */
/*   Updated: 2026/11/13 12:00:00 by migueltolino     ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static char	*append(char *buf, size_t len, char *chunk, size_t n)
{
	char	*new_buf;

	new_buf = ft_calloc(len + n + 1, 1);
	if (new_buf)
	{
		ft_memcpy(new_buf, buf, len);
		ft_memcpy(new_buf + len, chunk, n);
	}
	free(buf);
	return (new_buf);
}

static char	*read_all(int fd)
{
	char	chunk[4096];
	char	*buf;
	size_t	len;
	ssize_t	n;

	buf = ft_calloc(1, 1);
	len = 0;
	n = read(fd, chunk, sizeof(chunk));
	while (buf && n > 0)
	{
		buf = append(buf, len, chunk, n);
		len += n;
		n = read(fd, chunk, sizeof(chunk));
	}
	if (n < 0)
	{
		free(buf);
		return (NULL);
	}
	return (buf);
}

char	*read_file(t_game *game, const char *path)
{
	int		fd;
	char	*buf;

	fd = open(path, O_RDONLY);
	if (fd < 0)
		error_exit(game, strerror(errno));
	buf = read_all(fd);
	close(fd);
	if (!buf)
		error_exit(game, "Could not read the map file");
	return (buf);
}
