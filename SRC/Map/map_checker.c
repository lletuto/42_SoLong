/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_checker.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lle-tuto <lle-tuto@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/08 10:39:19 by lle-tuto          #+#    #+#             */
/*   Updated: 2025/01/20 16:56:03 by lle-tuto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"
#include "struct.h"

static int	wall_check(int floors, char **matrix)
{
	int	y;
	int	x;
	int	len;

	y = 0;
	x = 0;
	len = 0;
	while (matrix[y][x] && matrix[floors - 1][x])
	{
		if (!(matrix[y][x] == '1' && matrix[floors - 1][x] == '1'))
			return (-1);
		x++;
	}
	y++;
	len = line_len(matrix[y]);
	while (y < floors - 1)
	{
		if (!(matrix[y][0] == '1' && matrix[y][len - 1] == '1'))
			return (-1);
		y++;
	}
	return (1);
}

char	**matrix_creator(int fd, int floors)
{
	int		i;
	char	**matrix;
	char	*line;

	i = 0;
	line = NULL;
	matrix = malloc(sizeof(char *) * floors + 1);
	if (!matrix)
		return (NULL);
	while (i < floors)
	{
		line = get_next_line(fd);
		matrix[i] = ft_strdup(line);
		if (!matrix[i])
			matrix = free_matrix(matrix, floors);
		free(line);
		line = NULL;
		i++;
	}
	return (matrix);
}

static int	floors_count(int fd)
{
	char	*line;
	int		floors;

	line = get_next_line(fd);
	floors = 0;
	if (!line)
		return (-1);
	while (line != NULL)
	{
		free(line);
		line = get_next_line(fd);
		floors++;
	}
	free(line);
	return (floors);
}

static t_map	map_checker(char **matrix, int floors, t_map map)
{
	if (shape_check(matrix, floors) < 0)
		map.error_msg = 3;
	else if (element_check(matrix, floors) < 0)
		map.error_msg = 4;
	else if (wall_check(floors, matrix) < 0)
		map.error_msg = 5;
	if (map.error_msg == 1)
	{
		map = map_maker(matrix, floors, map);
		if (way_finder(matrix, map) < 0)
			map.error_msg = 6;
		else
			map.error_msg = 1;
	}
	return (map);
}

t_map	map_test(char *map_name, t_map map)
{
	int	fd;
	int	floors;

	fd = open(map_name, O_RDONLY);
	floors = 0;
	floors = floors_count(fd);
	if (floors < 0)
	{
		map.error_msg = 2;
		close(fd);
		return (map);
	}
	close(fd);
	fd = open(map_name, O_RDONLY);
	map.matrix = matrix_creator(fd, floors);
	close(fd);
	map = map_checker(map.matrix, floors, map);
	map.matrix = free_matrix(map.matrix, floors);
	return (map);
}
