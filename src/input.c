/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akjoerse <akjoerse@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/28 11:35:01 by daflynn           #+#    #+#             */
/*   Updated: 2026/03/06 11:02:44 by akjoerse         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

#define MOVE_SPEED 0.05
#define ROT_SPEED 0.03
#define ESC_KEY 65307
#define LEFT_KEY 65361
#define RIGHT_KEY 65363
// Margin is used to prevent player from getting too close to walls and "sticking" to them
#define MARGIN 0.2

/*Remember that MARGIN needs to be multiplied by the player's direction vectors
for better collision detection. Removal of this is the former naive approach */
static void	move_player(t_game *game, double direction)
{
	double	new_x;
	double	new_y;

	new_x = game->guy->x_pos + (game->guy->x_dir * MOVE_SPEED * direction);
	new_y = game->guy->y_pos + (game->guy->y_dir * MOVE_SPEED * direction);
	if (!is_wall(game, new_x + (MARGIN*game->guy->x_dir), game->guy->y_pos))
		game->guy->x_pos = new_x;
	if (!is_wall(game, game->guy->x_pos, new_y + (MARGIN*game->guy->y_dir)))
		game->guy->y_pos = new_y;
}

/*It is confusing as hell due to how the coordinates work
but remember that margin is multiplied by negative x-direction 
when strafing left*/
static void	strafe_player(t_game *game, double direction)
{
	double	new_x;
	double	new_y;

	new_x = game->guy->x_pos + (game->guy->y_dir * MOVE_SPEED * direction);
	new_y = game->guy->y_pos + (-game->guy->x_dir * MOVE_SPEED * direction);
	if (!is_wall(game, new_x + (MARGIN*game->guy->y_dir), game->guy->y_pos))
		game->guy->x_pos = new_x;
	if (!is_wall(game, game->guy->x_pos, new_y + (MARGIN*-(game->guy->x_dir))))
		game->guy->y_pos = new_y;
}

static t_dir	dir_enums(int keycode)
{
	if (keycode == 'w' || keycode == 'W')
		return (FORWARDS);
	if (keycode == 's' || keycode == 'S')
		return (BACKWARDS);
	if (keycode == 'a' || keycode == 'A')
		return (STRAFE_LEFT);
	if (keycode == 'd' || keycode == 'D')
		return (STRAFE_RIGHT);
	if (keycode == LEFT_KEY)
		return (COUNTERCLOCKWISE);
	if (keycode == RIGHT_KEY)
		return (CLOCKWISE);
	return (STILL);
}

int	handle_keypress(int keycode, t_game *game)
{
	t_dir	dir;

	if (keycode == ESC_KEY)
	{
		cleanup(game);
		exit(0);
	}
	dir = dir_enums(keycode);
	if (dir == FORWARDS)
		move_player(game, 1.0);
	if (dir == BACKWARDS)
		move_player(game, -1.0);
	if (dir == COUNTERCLOCKWISE)
		rotate_player(game, -ROT_SPEED);
	if (dir == CLOCKWISE)
		rotate_player(game, ROT_SPEED);
	if (dir == STRAFE_LEFT)
		strafe_player(game, 1.0);
	if (dir == STRAFE_RIGHT)
		strafe_player(game, -1.0);
	render_frame(game);
	return (0);
}

int	handle_close(t_game *game)
{
	cleanup(game);
	exit(0);
	return (0);
}
