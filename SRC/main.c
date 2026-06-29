/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lle-tuto <lle-tuto@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/10 14:54:21 by lle-tuto          #+#    #+#             */
/*   Updated: 2025/01/20 16:52:20 by lle-tuto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"
#include "struct.h"

int	main(int argc, char **argv)
{
	int		game;
	t_map	map;

	map.error_msg = 1;
	if (argc != 2)
	{
		putstr2("Error\n You didn't properly chose a map.");
		return (0);
	}
	map = map_test(argv[1], map);
	error_print(map.error_msg);
	if (map.error_msg != 1)
		return (0);
	map.matrix = new_matrix(map, argv[1]);
	game = init(map);
	error_game(game);
	map.matrix = free_matrix(map.matrix, map.floors);
	return (1);
}
