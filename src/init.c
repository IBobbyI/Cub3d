/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rlarbi <rlarbi@student.42nice.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/24 12:19:50 by boschwie          #+#    #+#             */
/*   Updated: 2025/11/12 17:15:50 by rlarbi           ###   ########.fr       */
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
	int	screen_w;
	int	screen_h;

	ctxt->mlx->mlx = mlx_init();
	if (!ctxt->mlx->mlx)
		return (ERROR);
	mlx_get_screen_size(ctxt->mlx->mlx, &screen_w, &screen_h);
	ctxt->mlx->mlx_win = mlx_new_window(ctxt->mlx->mlx, screen_w, screen_h,
			filename);
	if (!ctxt->mlx->mlx_win)
		return (ERROR);
	ctxt->mlx->img = mlx_new_image(ctxt->mlx->mlx, screen_w, screen_h);
	if (!ctxt->mlx->img)
		return (ERROR);
	ctxt->mlx->addr = mlx_get_data_addr(ctxt->mlx->img,
			&ctxt->mlx->bits_per_pixel, &ctxt->mlx->line_length,
			&ctxt->mlx->endian);
	if (!ctxt->mlx->addr)
		return (ERROR);
	ctxt->mlx->screen_width = screen_w;
	ctxt->mlx->screen_height = screen_h;
	return (SUCCESS);
}
