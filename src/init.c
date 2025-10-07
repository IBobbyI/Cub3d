/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/24 12:19:50 by boschwie          #+#    #+#             */
/*   Updated: 2025/10/07 15:26:00 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cube.h"
#include "constants.h"

void	initialize_ctxt(t_context *ctxt, t_game *game, t_player *player)
{
	ctxt->game = game;
	ctxt->player = player;
}

int	initialize_mlx(char *filename, t_context *ctxt)
{
	ctxt->mlx->mlx = mlx_init();
	ctxt->mlx->mlx_win = mlx_new_window(ctxt->mlx->mlx, WDW_HEIGHT, WDW_WIDTH,
			filename);
	ctxt->mlx->img = mlx_new_image(ctxt->mlx->mlx, WDW_HEIGHT, WDW_WIDTH);
	ctxt->mlx->addr = mlx_get_data_addr(ctxt->mlx->img,
			&ctxt->mlx->bits_per_pixel, &ctxt->mlx->line_length,
			&ctxt->mlx->endian);
	return (SUCCESS);
}
