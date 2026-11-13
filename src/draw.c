/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: migueltolino <migueltolino@student.42.fr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/13 12:00:00 by migueltolino      #+#    #+#             */
/*   Updated: 2026/11/13 12:00:00 by migueltolino     ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	put_pixel(t_img *img, int x, int y, unsigned int color)
{
	char	*dst;

	dst = img->addr + y * img->line + x * (img->bpp / 8);
	*(unsigned int *)dst = color;
}

static unsigned int	sample(t_img *spr, int tile, int dx, int dy)
{
	int		sx;
	int		sy;
	char	*src;

	sx = dx * spr->width / tile;
	sy = dy * spr->height / tile;
	src = spr->addr + sy * spr->line + sx * (spr->bpp / 8);
	return (*(unsigned int *)src);
}

void	draw_sprite(t_game *game, t_img *spr, int px, int py)
{
	int				dx;
	int				dy;
	unsigned int	color;

	dy = 0;
	while (dy < game->tile)
	{
		dx = 0;
		while (dx < game->tile)
		{
			color = sample(spr, game->tile, dx, dy);
			if ((color >> 24) == 0)
				put_pixel(&game->frame, px + dx, py + dy, color);
			dx++;
		}
		dy++;
	}
}
