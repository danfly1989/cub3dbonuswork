/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akjoerse <akjoerse@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/28 16:24:33 by daflynn           #+#    #+#             */
/*   Updated: 2026/03/07 12:57:37 by daflynn          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include "parse_map_utils.h"

void	set_ns_direction(t_game *game, char c)
{
	if (c == 'N')
	{
		game->guy->x_dir = 0.0;
		game->guy->y_dir = -1.0;
		game->guy->x_plane = 0.66;
		game->guy->y_plane = 0.0;
	}
	else
	{
		game->guy->x_dir = 0.0;
		game->guy->y_dir = 1.0;
		game->guy->x_plane = 0.66;
		game->guy->y_plane = 0.0;
	}
}

void	set_player_direction(t_game *game, char c)
{
	if (c == 'N' || c == 'S')
		set_ns_direction(game, c);
	else
	{
		game->guy->y_dir = 0.0;
		if (c == 'E')
		{
			game->guy->x_dir = 1.0;
			game->guy->y_plane = 0.66;
		}
		else
		{
			game->guy->x_dir = -1.0;
			game->guy->y_plane = -0.66;
		}
		game->guy->x_plane = 0.0;
	}
}

/*
* Existence & empty string check per row
* increments when line not empty, stops at first empty line
* both in terms of not existing or containing only '\0'
*/
int	count_map_rows(char **lines, int start)
{
	int	count;

	count = 0;
	while (lines[start + count] && lines[start + count][0] != '\0')
		count++;
	return (count);
}