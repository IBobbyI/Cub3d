/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap_render.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/07 17:30:00 by rlarbi            #+#    #+#             */
/*   Updated: 2026/01/26 10:41:36 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <math.h>
#include <stdlib.h>

#include "cube.h"
#include "raycast.h"
#include "constants.h"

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
			params[5] = OFFSET_X + params[4] * cell_s;
			params[6] = OFFSET_Y + params[3] * cell_s;
			draw_cell_at(ctxt, params[5], params[6], cell_s,
				get_tile_color(ctxt, params[1] + params[4],
					params[2] + params[3]));
			params[4]++;
		}
		params[3]++;
	}
}

/* Draw white border around minimap with specified thickness */
/**
 * Divide this function in two separate modules to fit the norm
 */
static void	draw_minimap_border(t_context *ctxt, int mm_size)
{
	int	x;
	int	y;
	int	thickness;

	thickness = BORDER_THICKNESS;
	x = -thickness;
	while (x < mm_size + thickness)
	{
		y = -thickness;
		while (y < thickness)
		{
			my_mlx_pixel_put(ctxt->mlx, OFFSET_X + x, OFFSET_Y + y, BORDER_COLOR);
			my_mlx_pixel_put(ctxt->mlx, OFFSET_X + x, OFFSET_Y + mm_size - 1 - y,
				BORDER_COLOR);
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
			my_mlx_pixel_put(ctxt->mlx, OFFSET_X + x, OFFSET_Y + y, BORDER_COLOR);
			my_mlx_pixel_put(ctxt->mlx, OFFSET_X + mm_size - 1 - x, OFFSET_Y + y,
				BORDER_COLOR);
			++x;
		}
		++y;
	}
}

static int	step_direction(int from, int to)
{
	if (from < to)
		return (1);
	if (from > to)
		return (-1);
	return (0);
}

static void	init_line_params(t_line_params *p, int x0, int y0, int x1, int y1)
{
	p->dx = abs(x1 - x0);
	p->dy = -abs(y1 - y0);
	p->step_x = step_direction(x0, x1);
	p->step_y = step_direction(y0, y1);
	p->err = p->dx + p->dy;
}

/**
 * Handle too many args issue
 */
static void	draw_line(t_context *ctxt, int x0, int y0, int x1, int y1, int color)
{
	t_line_params	lp;
	int				e2;

	init_line_params(&lp, x0, y0, x1, y1);
	while (1)
	{
		my_mlx_pixel_put(ctxt->mlx, x0, y0, color);
		if (x0 == x1 && y0 == y1)
			break ;
		e2 = 2 * lp.err;
		if (e2 >= lp.dy)
		{
			lp.err += lp.dy;
			x0 += lp.step_x;
		}
		if (e2 <= lp.dx)
		{
			lp.err += lp.dx;
			y0 += lp.step_y;
		}
	}
}

static double	trace_minimap_ray(t_context *ctxt, double vx, double vy,
		double max_world_range)
{
	const double	step = RAY_STEP;
	double			dist;
	double			sample_x;
	double			sample_y;

	dist = 0.0;
	while (dist < max_world_range)
	{
		sample_x = ctxt->player->pos.x + vx * dist;
		sample_y = ctxt->player->pos.y + vy * dist;
		if (sample_x < 0 || sample_y < 0
			|| sample_x >= ctxt->game->width || sample_y >= ctxt->game->height)
			break ;
		if (ctxt->game->map[(int)sample_y][(int)sample_x] == '1')
			break ;
		dist += step;
	}
	if (dist > max_world_range)
		dist = max_world_range;
	return (dist);
}

static void	normalize_edge(double edge[2])
{
	double	len;

	len = sqrt(edge[0] * edge[0] + edge[1] * edge[1]);
	if (len > 0.0)
	{
		edge[0] /= len;
		edge[1] /= len;
	}
}

static void	draw_fov_edge(t_context *ctxt, double edge[2],
		int center_x, int center_y, int cell_s, int color,
		double max_world_range)
{
	double	range;
	int		end_x;
	int		end_y;

	normalize_edge(edge);
	range = trace_minimap_ray(ctxt, edge[0], edge[1], max_world_range);
	if (range <= 0.0)
		return ;
	end_x = center_x + (int)(edge[0] * range * cell_s);
	end_y = center_y + (int)(edge[1] * range * cell_s);
	draw_line(ctxt, center_x, center_y, end_x, end_y, color);
}

void	draw_player_fov(t_context *ctxt, int center_x, int center_y,
		int cell_s, int minimap_size)
{
	t_player	*pl;
	double		left_edge[2];
	double		right_edge[2];
	double		max_world_range;

	if (!ctxt || !ctxt->player)
		return ;
	pl = ctxt->player;
	max_world_range = (double)(minimap_size / cell_s) / 2.0;
	left_edge[0] = pl->dir.x + pl->plane.x;
	left_edge[1] = pl->dir.y + pl->plane.y;
	right_edge[0] = pl->dir.x - pl->plane.x;
	right_edge[1] = pl->dir.y - pl->plane.y;
	draw_fov_edge(ctxt, left_edge, center_x, center_y, cell_s, FOV_COLOR,
		max_world_range);
	draw_fov_edge(ctxt, right_edge, center_x, center_y, cell_s, FOV_COLOR,
		max_world_range);
}

/* Draw complete minimap with viewport, border and player marker */
void	draw_minimap(t_context *ctxt)
{
	int	minimap_size;
	int	cell_size;
	int	center_x;
	int	center_y;

	if (!ctxt || !ctxt->game || !ctxt->game->map || !ctxt->player)
		return ;
	minimap_size = MINIMAP_SIZE;
	cell_size = CELL_SIZE;
	center_x = OFFSET_X + minimap_size / 2;
	center_y = OFFSET_Y + minimap_size / 2;
	render_minimap_viewport(ctxt, minimap_size, cell_size);
	draw_minimap_border(ctxt, minimap_size);
	draw_player_fov(ctxt, center_x, center_y, cell_size, minimap_size);
	draw_player_center(ctxt, center_x, center_y);
}
