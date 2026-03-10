/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input_mouse.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akjoerse <akjoerse@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/06 11:02:44 by akjoerse          #+#    #+#             */
/*   Updated: 2026/03/06 11:02:44 by akjoerse         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

#define MOUSE_SENSITIVITY 0.003


void	rotate_player(t_game *game, double angle)
{
	double	old_dir_x;
	double	old_plane_x;

	old_dir_x = game->guy->x_dir;
	game->guy->x_dir = (game->guy->x_dir * cos(angle))
		- (game->guy->y_dir * sin(angle));
	game->guy->y_dir = (old_dir_x * sin(angle))
		+ (game->guy->y_dir * cos(angle));
	old_plane_x = game->guy->x_plane;
	game->guy->x_plane = (game->guy->x_plane * cos(angle))
		- (game->guy->y_plane * sin(angle));
	game->guy->y_plane = (old_plane_x * sin(angle))
		+ (game->guy->y_plane * cos(angle));
}

static void	rotate_from_mouse(t_game *game, int x)
{
	int		delta;
	double	angle;

	delta = x - game->mlx->mouse_x;
	angle = MOUSE_SENSITIVITY * (double)delta;
	game->mlx->warping = 1;
	mlx_mouse_move(game->mlx->mlx, game->mlx->win,
		game->mlx->screen_width / 2, game->mlx->screen_height / 2);
	game->mlx->mouse_x = game->mlx->screen_width / 2;
	rotate_player(game, angle);
}

int	handle_mouse(int x, int y, t_game *game)
{
	if (!game->mlx->mouse_family)
		return (0);
	if (game->mlx->warping)
	{
		game->mlx->warping = 0;
		return (0);
	}
	if (game->mlx->mouse_x == -1)
	{
		game->mlx->mouse_x = x;
		return (0);
	}
	rotate_from_mouse(game, x);
	render_frame(game);
	(void)y;
	return (1);
}

int	welcome_mouse(t_game *game)
{
	game->mlx->mouse_family = 1;
	game->mlx->mouse_x = -1;
	return (1);
}

int	goodbye_mouse(t_game *game)
{
	game->mlx->mouse_family = 0;
	return (1);
}
