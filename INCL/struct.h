/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   struct.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lle-tuto <lle-tuto@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/09 11:16:24 by lle-tuto          #+#    #+#             */
/*   Updated: 2025/01/24 14:01:17 by lle-tuto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef STRUCT_H
# define STRUCT_H

typedef struct s_map
{
	int		floors;
	int		rows;
	int		coll;
	int		player_x;
	int		player_y;
	int		exit_x;
	int		exit_y;
	int		error_msg;
	char	**matrix;

}			t_map;

typedef struct s_win
{
	void	*mlx;
	void	*win;
	void	*grass;
	void	*wall;
	void	*cheese;
	void	*crab;
	void	*exit;
	void	*crab_exit;
	int		win_width;
	int		win_height;
	int		img_width;
	int		img_height;
	int		moves;

	t_map	*map;
}			t_win;

#endif