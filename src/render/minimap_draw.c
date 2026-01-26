/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap_draw.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/07 17:30:00 by rlarbi            #+#    #+#             */
/*   Updated: 2026/01/26 11:26:07 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cube.h"
#include "raycast.h"
#include "constants.h"

/* Draw a square cell on minimap at given screen position with color */
void	draw_cell_at(t_context *ctxt, int screen_x, int screen_y,
		int cell_s)
{
	int	px;
	int	py;
	int	color;

	color = get_tile_color(ctxt, screen_x / cell_s, screen_y / cell_s);
	py = 0;
	while (py < cell_s)
	{
		px = 0;
		while (px < cell_s)
		{
			my_mlx_pixel_put(ctxt->mlx, screen_x + px, screen_y + py, color);
			px++;
		}
		py++;
	}
}

/* Draw red dot at player position on minimap */
void	draw_player_center(t_context *ctxt, int center_x, int center_y)
{
	int	px;
	int	py;
	int	size;

	size = PLAYER_SIZE;
	py = -3;
	while (py <= 3)
	{
		px = -3;
		while (px <= 3)
		{
			my_mlx_pixel_put(ctxt->mlx, center_x + px, center_y + py,
				PLAYER_COLOR);
			++px;
		}
		++py;
	}
}

/* Get color for minimap tile: black for walls, gray for floor */
int	get_tile_color(t_context *ctxt, int tile_x, int tile_y)
{
	if (tile_x >= 0 && tile_x < ctxt->game->width
		&& tile_y >= 0 && tile_y < ctxt->game->height)
	{
		if (ctxt->game->map[tile_y][tile_x] == '1')
			return (BLACK);
		else
			return (SILVER);
	}
	return (CYPRUS);
}
