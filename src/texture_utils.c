/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: daflynn <daflynn@student.42berlin.de>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/28 14:34:25 by daflynn           #+#    #+#             */
/*   Updated: 2026/02/28 14:34:37 by daflynn          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"


int	get_texture_index(t_ray *ray)
{
	if (ray->side == 0)
	{
		if (ray->ray_dir_x > 0)
			return (2);
		return (3);
	}
	if (ray->ray_dir_y > 0)
		return (1);
	return (0);
}

/*find exact hit position along wall face
strip cell index to get 0-1 fraction along face
scale to texture width for tex_x column index
flip tex_x for correct orientation on some faces*/
void	calculate_texture_coords(t_game *game, t_ray *ray, t_img *tex)
{
	double	wall_hit_pos;

	if (ray->side == 0)
		wall_hit_pos = game->guy->y_pos + ray->perp_wall_dist * ray->ray_dir_y;
	else
		wall_hit_pos = game->guy->x_pos + ray->perp_wall_dist * ray->ray_dir_x;
	wall_hit_pos -= floor(wall_hit_pos);
	ray->tex_x = (int)(wall_hit_pos * (double)tex->width);
	if ((ray->side == 0 && ray->ray_dir_x > 0)
		|| (ray->side == 1 && ray->ray_dir_y < 0))
		ray->tex_x = tex->width - ray->tex_x - 1;
}

unsigned int	get_tex_pixel(t_img *tex, int x, int y)
{
	char	*dst;

	if (x < 0 || x >= tex->width || y < 0 || y >= tex->height)
		return (0);
	dst = tex->addr + (y * tex->line_length + x * (tex->bits_per_pixel / 8));
	return (*(unsigned int *)dst);
}


void	load_textures(t_game *game)
{
	int		i;
	t_img	*tex;

	i = 0;
	while (i < 4)
	{
		tex = &game->mlx->texture[i];
		tex->img = mlx_xpm_file_to_image(game->mlx->mlx,
				game->tex_path[i], &tex->width, &tex->height);
		if (!tex->img)
		{
			ft_putstr_fd("Error\nCannot load texture: ", 2);
			ft_putstr_fd(game->tex_path[i], 2);
			ft_putstr_fd("\n", 2);
			exit(1);
		}
		tex->addr = mlx_get_data_addr(tex->img,
				&tex->bits_per_pixel,
				&tex->line_length,
				&tex->endian);
		i++;
	}
}
