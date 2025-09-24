/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mlx.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 16:08:44 by boschwie          #+#    #+#             */
/*   Updated: 2025/09/24 11:56:08 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cube.h"
#include "types.h"
#include "constants.h"

int	free_mlx(t_context *ctxt)
{
	mlx_destroy_image(ctxt->mlx.mlx, ctxt->mlx.img);
	mlx_destroy_window(ctxt->mlx.mlx, ctxt->mlx.mlx_win);
	mlx_destroy_display(ctxt->mlx.mlx);
	free(ctxt->mlx.mlx);
	free(ctxt);
	exit (SUCCESS);
}

int	initialize_mlx(char *filename, t_context *ctxt)
{
	ctxt->mlx.mlx = mlx_init();
	ctxt->mlx.mlx_win = mlx_new_window(ctxt->mlx.mlx, WDW_HEIGHT, WDW_WIDTH,
			filename);
	ctxt->mlx.img = mlx_new_image(ctxt->mlx.mlx, WDW_HEIGHT, WDW_WIDTH);
	return (SUCCESS);
}
