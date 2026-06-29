/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lle-tuto <lle-tuto@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/10 15:51:37 by lle-tuto          #+#    #+#             */
/*   Updated: 2025/01/23 17:19:55 by lle-tuto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"
#include "struct.h"

int	line_len(char *line)
{
	int	i;

	i = 0;
	while (line[i] && line[i] != '\n')
		i++;
	return (i);
}

char	**free_matrix(char **matrix, int floors)
{
	int	i;

	i = 0;
	while (i < floors)
	{
		free(matrix[i]);
		i++;
	}
	free(matrix);
	return (NULL);
}

void	init_game(t_win *game, t_map *map)
{
	game->mlx = NULL;
	game->win = NULL;
	game->grass = NULL;
	game->wall = NULL;
	game->cheese = NULL;
	game->crab = NULL;
	game->exit = NULL;
	game->crab_exit = NULL;
	game->map = map;
}
