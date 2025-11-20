/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/24 12:19:50 by boschwie          #+#    #+#             */
/*   Updated: 2025/11/20 15:40:58 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cube.h"
#include "constants.h"

int	initialize_mlx(char *filename, t_context *ctxt)
{
	ctxt->mlx->mlx = mlx_init();
	ctxt->mlx->mlx_win = mlx_new_window(ctxt->mlx->mlx, WDW_WIDTH, WDW_HEIGHT,
			filename);
	ctxt->mlx->img = mlx_new_image(ctxt->mlx->mlx, WDW_WIDTH, WDW_HEIGHT);
	return (SUCCESS);
}
