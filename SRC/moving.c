/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   moving.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lle-tuto <lle-tuto@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/20 11:36:45 by lle-tuto          #+#    #+#             */
/*   Updated: 2025/01/24 14:22:47 by lle-tuto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"
#include "struct.h"

int	closing(t_win *game)
{
	if (game->map->coll == 0 && game->map->player_x == game->map->exit_x
		&& game->map->player_y == game->map->exit_y)
		ft_printf("YOU WON \n\nYou're amazing, I knew it.\n\n");
	mlx_destroy_image(game->mlx, game->grass);
	mlx_destroy_image(game->mlx, game->wall);
	mlx_destroy_image(game->mlx, game->cheese);
	mlx_destroy_image(game->mlx, game->crab);
	mlx_destroy_image(game->mlx, game->exit);
	mlx_destroy_image(game->mlx, game->crab_exit);
	mlx_destroy_window(game->mlx, game->win);
	mlx_destroy_display(game->mlx);
	free(game->mlx);
	game->map->matrix = free_matrix(game->map->matrix, game->map->floors);
	exit(0);
}

static char	**where_is_d(t_win *game)
{
	int	y;
	int	x;

	y = 0;
	while (y < game->map->floors)
	{
		x = 0;
		while (game->map->matrix[y][x])
		{
			if (game->map->matrix[y][x] == 'D')
			{
				game->map->matrix[game->map->player_y]
				[game->map->player_x] = 'P';
				game->map->matrix[y][x] = 'E';
			}
			x++;
		}
		y++;
	}
	return (game->map->matrix);
}

static void	make_d(t_win *game, int pos_x, int pos_y)
{
	game->map->matrix[game->map->player_y][game->map->player_x] = '0';
	game->map->player_x = pos_x;
	game->map->player_y = pos_y;
	game->map->matrix[game->map->player_y][game->map->player_x] = 'D';
	draw(*game);
	ft_printf("moves = %i\n", game->moves++);
}

static void	move(t_win *game, int pos_x, int pos_y)
{
	if (game->map->matrix[pos_y][pos_x] == '1')
		return ;
	if (game->map->matrix[pos_y][pos_x] == 'E')
	{
		if (game->map->coll == 0)
		{
			ft_printf("moves = %i\n", game->moves++);
			closing(game);
		}
		if (game->map->coll != 0)
		{
			make_d(game, pos_x, pos_y);
			return ;
		}
	}
	if (game->map->matrix[game->map->player_y][game->map->player_x] != 'D')
		game->map->matrix[game->map->player_y][game->map->player_x] = '0';
	if (game->map->matrix[pos_y][pos_x] == 'C')
		game->map->coll--;
	game->map->player_x = pos_x;
	game->map->player_y = pos_y;
	game->map->matrix = where_is_d(game);
	game->map->matrix[game->map->player_y][game->map->player_x] = 'P';
	draw(*game);
	ft_printf("moves = %i\n", game->moves++);
}

int	key_handler(int keycode, t_win *game)
{
	if (keycode == 65307)
		closing(game);
	if (keycode == 65362)
		move(game, game->map->player_x, game->map->player_y - 1);
	if (keycode == 65364)
		move(game, game->map->player_x, game->map->player_y + 1);
	if (keycode == 65361)
		move(game, game->map->player_x - 1, game->map->player_y);
	if (keycode == 65363)
		move(game, game->map->player_x + 1, game->map->player_y);
	return (game->moves);
}
