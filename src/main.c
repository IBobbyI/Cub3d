/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/30 17:34:27 by boschwie          #+#    #+#             */
/*   Updated: 2025/10/07 15:33:04 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <stdio.h>

#include "cube.h"
#include "types.h"
#include "helpers.h"
#include "constants.h"
#include "debug.h"

int	main(int ac, char **av)
{
	t_context	*ctxt;

	ctxt = malloc(sizeof(t_context));
	if (!ctxt)
		return (ERROR);
	mem_set(ctxt, 0, sizeof(*ctxt));
	ctxt->mlx = malloc(sizeof(*(ctxt->mlx)));
	if (!ctxt->mlx)
	{
		free_structs(ctxt);
		free(ctxt);
		return (ERROR);
	}
	mem_set(ctxt->mlx, 0, sizeof(*(ctxt->mlx)));
	ctxt->game = malloc(sizeof(*(ctxt->game)));
	if (!ctxt->game)
	{
		free_structs(ctxt);
		free(ctxt);
		return (ERROR);
	}
	mem_set(ctxt->game, 0, sizeof(*(ctxt->game)));
	initialize_mlx("Cub3D", ctxt);
	if (ac == 2)
		ctxt->pending_map_path = av[1];
	init_menu(ctxt);
	mlx_hook(ctxt->mlx->mlx_win, 2, 1, key_handler, ctxt);
	mlx_hook(ctxt->mlx->mlx_win, 17, 0, free_structs, ctxt);
	mlx_loop_hook(ctxt->mlx->mlx, app_loop, ctxt);
	mlx_loop(ctxt->mlx->mlx);
	free_structs(ctxt);
	return (SUCCESS);
}
