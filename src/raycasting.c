/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akjoerse <akjoerse@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/24 18:32:52 by daflynn           #+#    #+#             */
/*   Updated: 2026/03/06 10:42:56 by akjoerse         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*Check if falling outside legit coordinates
left of map, above map, below map, right of map
then check value of specific coordinate
True if wall or space. False otherwise*/
int	is_wall(t_game *game, int x, int y)
{
	if (x < 0 || y < 0 || y >= game->map_height)
		return (1);
	if ((x >= (int)ft_strlen(game->map[y])))
		return (1);
	return (game->map[y][x] == '1' || game->map[y][x] == ' ');
}

/*
Called within render_frame()for each 
particular column(x) on the screen
create a ray of specific direction defined by
ray->ray_dir_x and ray->ray_dir_y
truncate for map coordinates
Guard against division by zero
extract sign for step_x/step_y using bool table logic 
similar boolean addition trick for actual side distances*/
static void	init_ray(t_game *game, t_ray *ray, int x)
{
	ray->camera_x = 2 * x / (double)game->mlx->screen_width - 1;
	ray->ray_dir_x = game->guy->x_dir + game->guy->x_plane * ray->camera_x;
	ray->ray_dir_y = game->guy->y_dir + game->guy->y_plane * ray->camera_x;
	ray->map_x = (int)game->guy->x_pos;
	ray->map_y = (int)game->guy->y_pos;
	if (ray->ray_dir_x == 0)
		ray->delta_dist_x = 1e30;
	else
		ray->delta_dist_x = fabs(1 / ray->ray_dir_x);
	if (ray->ray_dir_y == 0)
		ray->delta_dist_y = 1e30;
	else
		ray->delta_dist_y = fabs(1 / ray->ray_dir_y);
	ray->step_x = (ray->ray_dir_x < 0) * -1 + (ray->ray_dir_x > 0);
	ray->step_y = (ray->ray_dir_y < 0) * -1 + (ray->ray_dir_y > 0);
	ray->side_dist_x = (ray->ray_dir_x < 0) * (game->guy->x_pos - ray->map_x)
		* ray->delta_dist_x + (ray->ray_dir_x >= 0)
		* (ray->map_x + 1.0 - game->guy->x_pos) * ray->delta_dist_x;
	ray->side_dist_y = (ray->ray_dir_y < 0) * (game->guy->y_pos - ray->map_y)
		* ray->delta_dist_y + (ray->ray_dir_y >= 0)
		* (ray->map_y + 1.0 - game->guy->y_pos) * ray->delta_dist_y;
	ray->hit = 0;
}

/*
take the smaller distance
and increment internal value in 
ray struct for that direction
No more specific angle needed for DDA
stop if wall is hit
*/
static void	cast_ray_until_hit(t_game *game, t_ray *ray)
{
	while (ray->hit == 0)
	{
		if (ray->side_dist_x < ray->side_dist_y)
		{
			ray->side_dist_x += ray->delta_dist_x;
			ray->map_x += ray->step_x;
			ray->side = 0;
		}
		else
		{
			ray->side_dist_y += ray->delta_dist_y;
			ray->map_y += ray->step_y;
			ray->side = 1;
		}
		if (is_wall(game, ray->map_x, ray->map_y))
			ray->hit = 1;
	}
}

/*Use side to select correct axis for perp_wall_dist
(1 - step) / 2 produces 0 or 1 to correct for wall face hit
calculate line_height from distance, draw_start and draw_end
clamped to screen bounds, stored in ray struct*/
static void	compute_wall_slice(t_game *game, t_ray *ray)
{
	if (ray->side == 0)
		ray->perp_wall_dist = (ray->map_x - game->guy->x_pos
				+ (1 - ray->step_x) / 2) / ray->ray_dir_x;
	else
		ray->perp_wall_dist = (ray->map_y - game->guy->y_pos
				+ (1 - ray->step_y) / 2) / ray->ray_dir_y;
	ray->line_height = (int)(game->mlx->screen_height / ray->perp_wall_dist);
	ray->draw_start = -(ray->line_height / 2) + (game->mlx->screen_height / 2);
	if (ray->draw_start < 0)
		ray->draw_start = 0;
	ray->draw_end = (ray->line_height / 2) + (game->mlx->screen_height / 2);
	if (ray->draw_end >= game->mlx->screen_height)
		ray->draw_end = game->mlx->screen_height - 1;
}

/*Call after each shift in player position
Draws in two dimensions, the math creating the 3D effect
calls ray functions per column in camera frame*/
void	render_frame(t_game *game)
{
	t_ray	ray;
	int		x;

	draw_background(game);
	x = 0;
	while (x < game->mlx->screen_width)
	{
		init_ray(game, &ray, x);
		cast_ray_until_hit(game, &ray);
		compute_wall_slice(game, &ray);
		draw_wall_column(game, &ray, x);
		x++;
	}
	draw_minimap(game);
	mlx_put_image_to_window(game->mlx->mlx, game->mlx->win,
		game->mlx->img.img, 0, 0);
}
