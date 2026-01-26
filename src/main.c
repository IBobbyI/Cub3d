/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/30 17:34:27 by boschwie          #+#    #+#             */
/*   Updated: 2026/01/26 09:50:27 by boschwie         ###   ########.fr       */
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

	if (ac != 2)
	{
		basic_error("Usage: ./cub3d <map.cub>");
		return (ERROR);
	}
	ctxt = malloc(sizeof(t_context));
	if (!ctxt)
		return (ERROR);
	ctxt->mlx = c_alloc(1, sizeof(*(ctxt->mlx)));
	if (!ctxt->mlx)
	{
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
	if (initialize_mlx("Cub3D", ctxt) == ERROR)
	{
		free_structs(ctxt);
		free(ctxt);
		return (ERROR);
	}
	if (validate_arguments(ctxt, av[1]) == ERROR)
	{
		free_structs(ctxt);
		free(ctxt);
		return (ERROR);
	}
	if (init_player_and_textures(ctxt) == ERROR)
	{
		free_structs(ctxt);
		free(ctxt);
		return (ERROR);
	}
	ctxt->state = APP_PLAYING;
	mlx_hook(ctxt->mlx->mlx_win, 2, 1, key_handler, ctxt);
	mlx_hook(ctxt->mlx->mlx_win, 3, 2, key_release_handler, ctxt);
	mlx_hook(ctxt->mlx->mlx_win, 6, 1L << 6, mouse_motion_handler, ctxt);
	mlx_hook(ctxt->mlx->mlx_win, 17, 0, free_structs, ctxt);
	mlx_loop_hook(ctxt->mlx->mlx, game_loop, ctxt);
	mlx_loop(ctxt->mlx->mlx);
	return (SUCCESS);
}
