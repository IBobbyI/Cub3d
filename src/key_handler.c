/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key_handler.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 16:50:28 by boschwie          #+#    #+#             */
/*   Updated: 2025/10/07 10:26:28 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>

#include "cube.h"
#include "constants.h"

int	key_handler(int key, t_context *ctxt)
{
	if (key == ESC)
	{
		free_structs(ctxt);
	}
	else if (key == UP || key == ARR_UP)
		printf("Pressed [UP]\n");
	else if (key == DOWN || key == ARR_DOWN)
		printf("Pressed [DOWN]\n");
	else if (key == LEFT || key == ARR_LEFT)
		printf("Pressed [LEFT]\n");
	else if (key == RIGHT || key == ARR_RIGHT)
		printf("Pressed [RIGHT]\n");
	else
		printf("Pressed [%d]\n", key);
	return (SUCCESS);
}
