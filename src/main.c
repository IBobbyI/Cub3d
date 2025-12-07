/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rlarbi <rlarbi@student.42nice.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/30 17:34:27 by boschwie          #+#    #+#             */
/*   Updated: 2025/12/07 18:40:19 by rlarbi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <stdio.h>
#include "cube.h"
#include "types.h"
#include "helpers.h"
#include "constants.h"
#include "debug.h"

/*Initialize context, MLX, menu and start game loop */
int	main(int ac, char **av)
{
	t_context	*ctxt;

	ctxt = malloc(sizeof(t_context));
	if (!ctxt)
		return (ERROR);
	ctxt->mlx = c_alloc(1, sizeof(*(ctxt->mlx)));
	if (!ctxt->mlx)
	{
		free_structs(ctxt);
		free(ctxt);
		return (ERROR);
	}
	ctxt->game = c_alloc(1, sizeof(*(ctxt->game)));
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
	if (ctxt->pending_map_path)
		attempt_start_game(ctxt);
	mlx_hook(ctxt->mlx->mlx_win, 2, 1, key_handler, ctxt);
	mlx_hook(ctxt->mlx->mlx_win, 3, 2, key_release_handler, ctxt);
	mlx_hook(ctxt->mlx->mlx_win, 6, 1L << 6, mouse_motion_handler, ctxt);
	mlx_hook(ctxt->mlx->mlx_win, 17, 0, free_structs, ctxt);
	mlx_loop_hook(ctxt->mlx->mlx, app_loop, ctxt);
	mlx_loop(ctxt->mlx->mlx);
	free_structs(ctxt);
	return (SUCCESS);
}
