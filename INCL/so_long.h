/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lle-tuto <lle-tuto@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/08 10:39:37 by lle-tuto          #+#    #+#             */
/*   Updated: 2025/01/24 11:36:40 by lle-tuto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H

# include "../libft2/libft.h"
# include "../minilibx-linux/mlx.h"
# include "struct.h"
# include <fcntl.h>
# include <stdlib.h>
# include <unistd.h>

/*Utils*/
void	init_game(t_win *game, t_map *map);
char	**free_matrix(char **matrix, int floors);
int		line_len(char *line);

/*Game manager*/
char	**new_matrix(t_map map, char *map_name);
void	draw_it(t_win *game, void *img, char letter);
int		draw(t_win game);
int		key_handler(int keycode, t_win *game);
int		init(t_map map);
int		closing(t_win *game);

/*Error printers*/
void	error_print(int number);
void	error_game(int number);
void	putstr2(char *str);

/*Map tests*/
int		shape_check(char **matrix, int floors);
int		way_finder(char **matrix, t_map map);
t_map	map_maker(char **matrix, int floors, t_map map);
int		element_check(char **matrix, int floors);
char	**matrix_creator(int fd, int floors);
t_map	map_test(char *map_name, t_map map);

#endif
