/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_msg.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lle-tuto <lle-tuto@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/10 12:55:49 by lle-tuto          #+#    #+#             */
/*   Updated: 2025/01/20 16:50:05 by lle-tuto         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"
#include "struct.h"

void	putstr2(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		write(2, &str[i], 1);
		i++;
	}
}

void	error_print(int number)
{
	ft_printf("\n\\\\\\\\\\\\\\Map check///////////////\n\n");
	if (number == 1)
		ft_printf("Good job ! Keep Going ! :)\n");
	if (number == 2)
		putstr2("Error\nYou forgot the map or it won't open ! :0\n");
	if (number == 3)
		putstr2("Error\nThis is not a rectangle. Do better. :|\n");
	if (number == 4)
		putstr2("Error\nYou don't have the right elements. :'(\n");
	if (number == 5)
		putstr2("Error\nYou messed up your walls. :o\n");
	if (number == 6)
		putstr2("Error\nThere is no way out without starving ! :->\n");
	if (number != 1)
		putstr2("\nThis isn't working...\n	It's not you it's me... :')\n\n");
}

void	error_game(int number)
{
	if (number == -1)
		putstr2("Error\nIt seems your initialisation failed.\n");
}
