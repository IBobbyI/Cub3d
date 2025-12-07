/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap_render.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rlarbi <rlarbi@student.42nice.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/07 17:30:00 by rlarbi            #+#    #+#             */
/*   Updated: 2025/12/07 18:40:14 by rlarbi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cube.h"
#include "raycast.h"

/* Render minimap tiles in viewport centered on player */
static void	render_minimap_viewport(t_context *ctxt, int mm_size, int cell_s)
{
	int	params[7];

	params[0] = mm_size / cell_s;
	params[1] = (int)ctxt->player->pos.x - params[0] / 2;
	params[2] = (int)ctxt->player->pos.y - params[0] / 2;
	params[3] = 0;
	while (params[3] < params[0])
	{
		params[4] = 0;
		while (params[4] < params[0])
		{
			params[5] = 20 + params[4] * cell_s;
			params[6] = 20 + params[3] * cell_s;
			draw_cell_at(ctxt, params[5], params[6], cell_s,
				get_tile_color(ctxt, params[1] + params[4],
					params[2] + params[3]));
			params[4]++;
		}
		params[3]++;
	}
}

/* Draw white border around minimap with specified thickness */
static void	draw_minimap_border(t_context *ctxt, int mm_size)
{
	int	x;
	int	y;
	int	thickness;

	thickness = 2;
	x = -thickness;
	while (x < mm_size + thickness)
	{
		y = -thickness;
		while (y < thickness)
		{
			my_mlx_pixel_put(ctxt->mlx, 20 + x, 20 + y, 0x00FFFFFF);
			my_mlx_pixel_put(ctxt->mlx, 20 + x, 20 + mm_size - 1 - y,
				0x00FFFFFF);
			++y;
		}
		++x;
	}
	y = -thickness;
	while (y < mm_size + thickness)
	{
		x = -thickness;
		while (x < thickness)
		{
			my_mlx_pixel_put(ctxt->mlx, 20 + x, 20 + y, 0x00FFFFFF);
			my_mlx_pixel_put(ctxt->mlx, 20 + mm_size - 1 - x, 20 + y,
				0x00FFFFFF);
			++x;
		}
		++y;
	}
}

/* Draw complete minimap with viewport, border and player marker */
void	draw_minimap(t_context *ctxt)
{
	int	minimap_size;
	int	cell_size;

	if (!ctxt || !ctxt->game || !ctxt->game->map || !ctxt->player)
		return ;
	minimap_size = 160;
	cell_size = 8;
	render_minimap_viewport(ctxt, minimap_size, cell_size);
	draw_minimap_border(ctxt, minimap_size);
	draw_player_center(ctxt, 20 + minimap_size / 2, 20 + minimap_size / 2);
}
