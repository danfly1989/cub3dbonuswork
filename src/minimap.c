/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: daflynn <daflynn@student.42berlin.de>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/10 18:04:32 by daflynn           #+#    #+#             */
/*   Updated: 2026/03/10 18:49:56 by daflynn          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

#define MM_TILE 8
#define MM_OFFSET 10



/*Draw a singular minimap tile with offset*/
static void draw_tile_mm(t_game * game, int col, int row, int color)
{
	int	i;
	int	j;

	i = 0;
	while(i < MM_TILE)
	{
		j = 0;
		while(j < MM_TILE)
		{
				put_pixel(game, MM_OFFSET + col * MM_TILE + i,
				MM_OFFSET + row * MM_TILE + j, color);
				j++;
		}
		i++;

	}
}

//placed before draw player because dependent
static void draw_direction_mm(t_game *game, int px, int py)
{
	int	i;

	i = 0;
	while(i < MM_TILE)
	{
		put_pixel(game, px + (int)(game->guy->x_dir * i),
		py + (int)(game->guy->y_dir * i), 0xFF0000);
		i++;
	}
}


static void draw_player_mm(t_game *game)
{
	int	px;
	int	py;
	int	i;

	px = MM_OFFSET + (int)(game->guy->x_pos * MM_TILE);
	py = MM_OFFSET + (int)(game->guy->y_pos * MM_TILE);
	i = -2;
	while (i <= 2)
	{
		put_pixel(game, px + i, py, 0xFF0000);
		put_pixel(game, px, py +i, 0xFF0000);
		i++;
	}
	draw_direction_mm(game, px, py);
}

void	draw_minimap(t_game *game)
{
	int row;
	int col; 

	row = 0;
	while (row < game->map_height)
	{
		col = 0;
		while(game->map[row][col])
		{
			if(game->map[row][col] == '1')
				draw_tile_mm(game, col, row, 0xFFFFFF);
			else if(game->map[row][col] != ' ')
				draw_tile_mm(game, col, row, 0x333333);
			col++;
		}
		row++;
	}
	draw_player_mm(game);
}
