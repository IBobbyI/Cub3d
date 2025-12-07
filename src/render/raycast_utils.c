/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rlarbi <rlarbi@student.42nice.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/07 17:30:00 by rlarbi            #+#    #+#             */
/*   Updated: 2025/12/07 17:49:32 by rlarbi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cube.h"
#include "raycast.h"

/* Put pixel at (x,y) with color directly to image buffer */
void	my_mlx_pixel_put(t_mlx *mlx, int x, int y, int color)
{
	char	*dst;
	int		bpp;

	if (!mlx || !mlx->addr)
		return ;
	if (x < 0 || x >= mlx->screen_width || y < 0 || y >= mlx->screen_height)
		return ;
	bpp = mlx->bits_per_pixel / 8;
	dst = mlx->addr + (y * mlx->line_length + x * bpp);
	*(unsigned int *)dst = (unsigned int)color;
}

/* Draw vertical line: ceiling, textured wall column, floor */
void	draw_vertical_line(t_context *ctxt, t_ray *ray, int x,
		int draw_start, int draw_end)
{
	int	y;
	int	ceiling_color;
	int	floor_color;
	int	draw_limits[2];

	ceiling_color = ctxt->game->map_info.ceiling_color;
	floor_color = ctxt->game->map_info.floor_color;
	y = 0;
	while (y < draw_start)
	{
		my_mlx_pixel_put(ctxt->mlx, x, y, ceiling_color);
		++y;
	}
	draw_limits[0] = draw_start;
	draw_limits[1] = draw_end;
	draw_textured_column(ctxt, ray, x, draw_limits);
	y = draw_end + 1;
	while (y < ctxt->mlx->screen_height)
	{
		my_mlx_pixel_put(ctxt->mlx, x, y, floor_color);
		++y;
	}
}
