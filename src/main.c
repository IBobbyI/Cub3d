/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/30 17:34:27 by boschwie          #+#    #+#             */
/*   Updated: 2025/10/26 19:08:55 by boschwie         ###   ########.fr       */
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
	int			error;
	t_context	*ctxt;

	error = 0;
	ctxt = c_alloc(1, sizeof(t_context));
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
	if (ac != 2)
	{
		free_structs(ctxt);
		free(ctxt);
		basic_error("Expecting unique path to a map file");
		return (ERROR);
	}
	else
		error = validate_arguments(ctxt, av[1]);
	if (!error)
	{
		print_map_info(ctxt->game);
		initialize_mlx(av[1], ctxt);
		mlx_hook(ctxt->mlx->mlx_win, 2, 1, key_handler, ctxt);
		mlx_hook(ctxt->mlx->mlx_win, 17, 0, free_structs, ctxt);
		mlx_loop(ctxt->mlx->mlx);
	}
	free_structs(ctxt);
	return (SUCCESS);
}
