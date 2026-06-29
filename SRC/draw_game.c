/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_game.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lle-tuto <lle-tuto@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/15 18:24:18 by lle-tuto          #+#    #+#             */
/*   Updated: 2025/01/21 18:46:27 by lle-tuto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"
#include "struct.h"

void	draw_it(t_win *game, void *img, char letter)
{
	int	x;
	int	w;
	int	h;
	int	y;

	y = 0;
	h = 0;
	while (y < game->map->floors && h <= game->win_height)
	{
		x = 0;
		w = 0;
		while (game->map->matrix[y][x] && w <= game->win_width)
		{
			if (game->map->matrix[y][x] == letter)
			{
				mlx_put_image_to_window(game->mlx, game->win, img, w, h);
			}
			x++;
			w += game->img_width;
		}
		y++;
		h += game->img_height;
	}
}
