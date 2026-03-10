/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cube3d.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akjoerse <akjoerse@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/24 20:53:13 by akjoerse          #+#    #+#             */
/*   Updated: 2026/03/07 12:00:00 by akjoerse         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUBE3D_H
# define CUBE3D_H

# include <stdlib.h>
# include <stdbool.h>
# include "guy.h"
# include "mlx.h"
# include "libft.h"

# define DEFWID 800
# define DEFHEI 800

# define RED "\033[1;31m"
# define GRN "\033[1;32m"
# define YLW "\033[1;33m"
# define BLU "\033[1;34m"
# define DEF "\033[0m"

# define DUMMY_MAP "map/12x12.map"

typedef struct s_cub
{
	struct s_mlx	*mlx;
	struct s_guy	*guy;
	struct s_map	*map;
}	t_cub;

typedef struct s_map
{
	bool			valid;
	struct s_guy	*guy;
	char			*file;
	char			*textures[4];
	int				*colors[2];
	int				map_start_line;
	int				map_end_line;
	int				y_max;
	int				x_max;
	int				**lines;
	int				***cell;
}	t_map;

typedef struct s_img
{
	void	*img;
	char	*addr;
	int		bits_per_pixel;
	int		line_length;
	int		endian;
	int		width;
	int		height;
}	t_img;

typedef struct s_mlx
{
	char	*adr;
	void	*win;
	void	*mlx;
	int		len;
	int		bpp;
	int		end;
	int		err;
	int		screen_width;
	int		screen_height;
	int		mouse_x;
	int		mouse_y;
	int		mousedelta_x;
	int		mousedelta_y;
	int		mouse_family;
	int		warping;
	t_img	texture[4];
	t_img	img;
}	t_mlx;

void	init_mlx(t_cub *c);
int		keychain(int key, void *param);
int		close_handler(void *param);
int		ptr_free(void *struct_ptr);
void	cub_exit(t_cub *c);
void	cub_free(t_cub *c);
void	error(char *msg);
void	debug_i(char *msg, int i);
void	debug(char *msg);
t_cub	*init_cub(void);

#endif
