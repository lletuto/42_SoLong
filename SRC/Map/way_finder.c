/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   way_finder.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lle-tuto <lle-tuto@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/08 15:21:14 by lle-tuto          #+#    #+#             */
/*   Updated: 2025/01/13 17:48:39 by lle-tuto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"
#include "struct.h"

static int	floodfill(t_map map, int p_y, int p_x, char **matrix)
{
	int	count;

	count = 0;
	if (matrix[p_y][p_x] == '1' || matrix[p_y][p_x] == 'V')
		return (0);
	if (matrix[p_y][p_x] == 'C')
		count++;
	matrix[p_y][p_x] = 'V';
	count += floodfill(map, p_y + 1, p_x, matrix);
	count += floodfill(map, p_y - 1, p_x, matrix);
	count += floodfill(map, p_y, p_x + 1, matrix);
	count += floodfill(map, p_y, p_x - 1, matrix);
	if (p_y == map.exit_y && p_x == map.exit_x)
		return (count + 1);
	return (count);
}

int	way_finder(char **matrix, t_map map)
{
	int	count;

	count = floodfill(map, map.player_y, map.player_x, matrix);
	if (count == map.coll + 1)
		return (1);
	return (-1);
}
