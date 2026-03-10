/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akjoerse <akjoerse@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/28 10:43:15 by daflynn           #+#    #+#             */
/*   Updated: 2026/03/06 10:42:56 by akjoerse         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	init_game(t_game *game)
{
	int	i;

	ft_bzero(game, sizeof(t_game));
	game->mlx = ft_calloc(1, sizeof(t_mlx));
	game->guy = ft_calloc(1, sizeof(t_guy));
	if (!game->mlx || !game->guy)
		parse_error("Memory allocation failed");
	game->mlx->screen_width = 1280;
	game->mlx->mouse_x = game->mlx->screen_width / 2;
	game->mlx->mousedelta_x = game->mlx->screen_width / 2;
	game->mlx->mouse_family = 0;
	game->mlx->screen_height = 720;
	game->mlx->mouse_y = game->mlx->screen_height / 2;
	game->mlx->mousedelta_y = game->mlx->screen_height / 2;
	game->floor_color = -1;
	game->ceil_color = -1;
	i = 0;
	while (i < 4)
		game->tex_path[i++] = NULL;
}

static void	init_window(t_game *game)
{
	game->mlx->mlx = mlx_init();
	if (!game->mlx->mlx)
		parse_error("mlx_init failed");
	game->mlx->win = mlx_new_window(game->mlx->mlx,
			game->mlx->screen_width, game->mlx->screen_height, "Cub3D");
	if (!game->mlx->win)
		parse_error("mlx_new_window failed");
	game->mlx->img.img = mlx_new_image(game->mlx->mlx,
			game->mlx->screen_width, game->mlx->screen_height);
	if (!game->mlx->img.img)
		parse_error("mlx_new_image failed");
	game->mlx->img.addr = mlx_get_data_addr(game->mlx->img.img,
			&game->mlx->img.bits_per_pixel,
			&game->mlx->img.line_length, &game->mlx->img.endian);
}

int	main(int argc, char **argv)
{
	t_game	game;

	if (argc != 2)
	{
		ft_putstr_fd("Usage: ./cub3D <map.cub>\n", 2);
		return (1);
	}
	init_game(&game);
	parse_cub_file(&game, argv[1]);
	init_window(&game);
	load_textures(&game);
	render_frame(&game);
	mlx_hook(game.mlx->win, 7, 1L << 4, welcome_mouse, &game);
	mlx_hook(game.mlx->win, 8, 1L << 5, goodbye_mouse, &game);
	mlx_hook(game.mlx->win, 6, 1L << 6, handle_mouse, &game);
	mlx_hook(game.mlx->win, 2, 1L << 0, handle_keypress, &game);
	mlx_hook(game.mlx->win, 17, 0, handle_close, &game);
	mlx_loop(game.mlx->mlx);
	return (0);
}
