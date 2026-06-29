/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_init.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lle-tuto <lle-tuto@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/09 11:36:12 by lle-tuto          #+#    #+#             */
/*   Updated: 2025/01/20 16:49:49 by lle-tuto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static int	*element_finder(char **matrix, char letter, int floors)
{
	int	x;
	int	y;
	int	*tab;

	y = 0;
	tab = malloc (sizeof (int) * 2);
	if (!tab)
		return (NULL);
	while (y < floors)
	{
		x = 0;
		while (matrix[y][x])
		{
			if (matrix[y][x] == letter)
			{
				tab[0] = y;
				tab[1] = x;
				return (tab);
			}
			x++;
		}
		y++;
	}
	return (NULL);
}

t_map	map_maker(char **matrix, int floors, t_map map)
{
	int		*player;
	int		*exit;

	map.floors = floors;
	map.rows = line_len(matrix[0]);
	map.coll = element_check(matrix, floors);
	if (map.coll < 0)
	{
		map.error_msg = 4;
		return (map);
	}		
	player = element_finder(matrix, 'P', floors);
	map.player_y = player[0];
	map.player_x = player[1];
	free(player);
	exit = element_finder(matrix, 'E', floors);
	map.exit_y = exit[0];
	map.exit_x = exit[1];
	free(exit);
	return (map);
}
