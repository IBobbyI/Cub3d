/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mlx.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 16:08:44 by boschwie          #+#    #+#             */
/*   Updated: 2025/09/24 14:31:43 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>

#include "cube.h"
#include "types.h"
#include "constants.h"

int	free_mlx(t_context *ctxt)
{
	if (ctxt && ctxt->mlx)
	{
		if (ctxt->mlx->img)
			mlx_destroy_image(ctxt->mlx->mlx, ctxt->mlx->img);
		if (ctxt->mlx->mlx_win)
			mlx_destroy_window(ctxt->mlx->mlx, ctxt->mlx->mlx_win);
		if (ctxt->mlx->mlx)
		{
			mlx_destroy_display(ctxt->mlx->mlx);
			free(ctxt->mlx->mlx);
		}
		free(ctxt->mlx);
	}
	free(ctxt);
	exit (SUCCESS);
}
