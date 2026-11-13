/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: migueltolino <migueltolino@student.42.fr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/13 12:00:00 by migueltolino      #+#    #+#             */
/*   Updated: 2026/11/13 12:00:00 by migueltolino     ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H

# include <errno.h>
# include <fcntl.h>
# include <stdlib.h>
# include <string.h>
# include <unistd.h>
# include "libft.h"
# include "mlx.h"

# define WIN_TITLE "so_long"
# define TEXT_COLOR 0xFFFF00
# define SHADOW_COLOR 0x000000

# define TILE_SIZE 50
# define MIN_TILE 8
# define MAX_WIN_W 1900
# define MAX_WIN_H 1000

# define PATH_FLOOR "sprites/xpm/0.xpm"
# define PATH_WALL "sprites/xpm/1.xpm"
# define PATH_ITEM "sprites/xpm/c.xpm"
# define PATH_EXIT "sprites/xpm/e.xpm"
# define PATH_PLAYER "sprites/xpm/p.xpm"

# define KEY_A 0
# define KEY_S 1
# define KEY_D 2
# define KEY_W 13
# define KEY_ESC 53
# define KEY_LEFT 123
# define KEY_RIGHT 124
# define KEY_DOWN 125
# define KEY_UP 126

# define ON_KEYDOWN 2
# define ON_EXPOSE 12
# define ON_DESTROY 17

typedef enum e_sprite
{
	SPR_FLOOR,
	SPR_WALL,
	SPR_ITEM,
	SPR_EXIT,
	SPR_PLAYER,
	SPR_COUNT
}	t_sprite;

typedef struct s_pos
{
	int	x;
	int	y;
}	t_pos;

typedef struct s_map
{
	char	**grid;
	int		width;
	int		height;
}	t_map;

typedef struct s_img
{
	void	*ptr;
	char	*addr;
	int		bpp;
	int		line;
	int		endian;
	int		width;
	int		height;
}	t_img;

typedef struct s_count
{
	int	players;
	int	exits;
	int	items;
}	t_count;

typedef struct s_flood
{
	char	*seen;
	int		*queue;
	int		head;
	int		tail;
}	t_flood;

typedef struct s_game
{
	struct s_bonus	*bonus;
	void			(*clear_extra)(struct s_game *game);
	t_map			map;
	void			*mlx;
	void			*win;
	t_img			frame;
	t_img			sprites[SPR_COUNT];
	t_pos			player;
	int				tile;
	int				collectibles;
	int				moves;
}	t_game;

void	error_exit(t_game *game, char *msg);
void	cleanup(t_game *game);
int		close_game(t_game *game);

char	*read_file(t_game *game, const char *path);
void	parse_map(t_game *game, const char *path);
void	validate_map(t_game *game);
void	check_path(t_game *game);

void	init_graphics(t_game *game);
void	load_sprites(t_game *game);
int		move_player(t_game *game, int dx, int dy);

void	put_pixel(t_img *img, int x, int y, unsigned int color);
void	draw_sprite(t_game *game, t_img *spr, int px, int py);
void	render_game(t_game *game);
void	setup_hooks(t_game *game);

#endif
