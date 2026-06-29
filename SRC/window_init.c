/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   window_init.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lle-tuto <lle-tuto@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/13 15:21:04 by lle-tuto          #+#    #+#             */
/*   Updated: 2025/01/24 14:24:04 by lle-tuto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"
#include "struct.h"

int	error_stop(t_win *game)
{
	ft_printf("Oops...something went wrong...I fear you're responsible\n\n");
	if (game->grass && game->mlx)
		mlx_destroy_image(game->mlx, game->grass);
	if (game->wall && game->mlx)
		mlx_destroy_image(game->mlx, game->wall);
	if (game->cheese && game->mlx)
		mlx_destroy_image(game->mlx, game->cheese);
	if (game->crab && game->mlx)
		mlx_destroy_image(game->mlx, game->crab);
	if (game->exit && game->mlx)
		mlx_destroy_image(game->mlx, game->exit);
	if (game->crab_exit && game->mlx)
		mlx_destroy_image(game->mlx, game->crab_exit);
	if (game->mlx && game->win)
		mlx_destroy_window(game->mlx, game->win);
	if (game->mlx)
	{
		mlx_destroy_display(game->mlx);
		free(game->mlx);
	}
	game->map->matrix = free_matrix(game->map->matrix, game->map->floors);
	exit(0);
}

int	draw(t_win game)
{
	draw_it(&game, game.grass, '0');
	draw_it(&game, game.exit, 'E');
	draw_it(&game, game.crab, 'P');
	draw_it(&game, game.wall, '1');
	draw_it(&game, game.cheese, 'C');
	draw_it(&game, game.crab_exit, 'D');
	return (0);
}

int	img_open(t_win *game)
{
	game->grass = mlx_xpm_file_to_image(game->mlx, "./images/decor2.xpm",
			&game->img_width, &game->img_height);
	game->wall = mlx_xpm_file_to_image(game->mlx, "./images/flower2.xpm",
			&game->img_width, &game->img_height);
	game->cheese = mlx_xpm_file_to_image(game->mlx, "./images/cheese.xpm",
			&game->img_width, &game->img_height);
	game->crab = mlx_xpm_file_to_image(game->mlx, "./images/crab.xpm",
			&game->img_width, &game->img_height);
	game->crab_exit = mlx_xpm_file_to_image(game->mlx, "./images/crab_idle.xpm",
			&game->img_width, &game->img_height);
	game->exit = mlx_xpm_file_to_image(game->mlx, "./images/exit.xpm",
			&game->img_width, &game->img_height);
	if (!game->crab || !game->cheese || !game->grass || !game->exit
		|| !game->wall || !game->crab_exit)
		return (-1);
	return (1);
}

int	init(t_map map)
{
	t_win	game;

	init_game(&game, &map);
	game.mlx = mlx_init();
	if (!game.mlx)
		error_stop(&game);
	game.moves = 1;
	if (img_open(&game) < 0)
		error_stop(&game);
	game.win_width = map.rows * game.img_width;
	game.win_height = map.floors * game.img_height;
	game.win = mlx_new_window(game.mlx, game.win_width, game.win_height,
			"so_long");
	if (!game.win)
		error_stop(&game);
	draw(game);
	mlx_hook(game.win, 2, 1L << 0, key_handler, &game);
	mlx_hook(game.win, 17, 0, closing, &game);
	mlx_loop(game.mlx);
	return (1);
}

char	**new_matrix(t_map map, char *map_name)
{
	int	fd;

	fd = open(map_name, O_RDONLY);
	map.matrix = matrix_creator(fd, map.floors);
	close(fd);
	return (map.matrix);
}
