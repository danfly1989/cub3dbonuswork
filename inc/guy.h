/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   guy.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akjoerse <akjoerse@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/24 20:47:46 by akjoerse          #+#    #+#             */
/*   Updated: 2026/03/07 12:00:00 by akjoerse         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GUY_H
# define GUY_H

typedef struct s_guy
{
	char	guy_facing_dir;
	double	x_pos;
	double	y_pos;
	double	x_dir;
	double	y_dir;
	double	x_plane;
	double	y_plane;
	int		guy_color_hex;
}				t_guy;

#endif
