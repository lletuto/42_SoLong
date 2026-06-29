/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_checker2.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lle-tuto <lle-tuto@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/10 14:42:55 by lle-tuto          #+#    #+#             */
/*   Updated: 2025/01/20 17:01:48 by lle-tuto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"
#include "struct.h"

static int	element_counter(int player, int exit, int coll)
{
	if (!(player == 1 && exit == 1))
		return (-1);
	if (coll < 1)
		return (-1);
	else
		return (1);
}

static int	count_this_one(char c, char letter)
{
	int	count;

	count = 0;
	if (c == letter)
		count++;
	return (count);
}

static int	counter(char **matrix, int floors)
{
	int	x;
	int	y;
	int	player;
	int	coll;
	int	exit;

	y = 0;
	player = 0;
	coll = 0;
	exit = 0;
	while (y < floors)
	{
		x = 0;
		while (matrix[y][x])
		{
			player += count_this_one(matrix[y][x], 'P');
			coll += count_this_one(matrix[y][x], 'C');
			exit += count_this_one(matrix[y][x], 'E');
			x++;
		}
		y++;
	}
	if (element_counter(player, exit, coll) < 0)
		return (-1);
	return (coll);
}

int	element_check(char **matrix, int floors)
{
	int	x;
	int	y;
	int	coll;

	y = 0;
	coll = 0;
	while (y < floors)
	{
		x = 0;
		while (matrix[y][x])
		{
			if (!(matrix[y][x] == '1' || matrix[y][x] == '0'
					|| matrix[y][x] == 'P' || matrix[y][x] == 'E'
					|| matrix[y][x] == 'C' || matrix[y][x] == '\n'))
				return (-1);
			x++;
		}
		y++;
	}
	coll = counter(matrix, floors);
	return (coll);
}

int	shape_check(char **matrix, int floors)
{
	int	size;
	int	new_size;
	int	y;

	y = 0;
	size = line_len(matrix[y]);
	y++;
	new_size = 0;
	while (y < floors)
	{
		new_size = line_len(matrix[y]);
		if (size != new_size)
			return (-1);
		y++;
	}
	return (size);
}
