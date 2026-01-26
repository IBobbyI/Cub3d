/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast_core.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/07 17:30:00 by rlarbi            #+#    #+#             */
/*   Updated: 2026/01/26 11:39:55 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cube.h"
#include "raycast.h"

/* Calculate wall height and draw limits from perpendicular distance */
void	calc_wall_params(t_ray *ray, int *line_h,
		int *draw_limits, int screen_h)
{
	double	perp_dist;

	if (ray->side == 0)
		perp_dist = ray->side_dist_x - ray->delta_dist_x;
	else
		perp_dist = ray->side_dist_y - ray->delta_dist_y;
	if (perp_dist < 0.001)
		perp_dist = 0.001;
	*line_h = (int)(screen_h / perp_dist);
	draw_limits[0] = -(*line_h) / 2 + screen_h / 2;
	draw_limits[1] = (*line_h) / 2 + screen_h / 2;
	if (draw_limits[0] < 0)
		draw_limits[0] = 0;
	if (draw_limits[1] >= screen_h)
		draw_limits[1] = screen_h - 1;
}

static void	init_draw_params(t_draw_params *p, int x,
	int draw_start, int draw_end)
{
	p->x = x;
	p->draw_start = draw_start;
	p->draw_end = draw_end;
}

/* Cast single ray for column x: init, DDA, calc params, draw */
void	cast_one_ray(t_context *ctxt, int x)
{
	t_ray			ray;
	t_draw_params	p;
	int				line_height;
	int				draw_limits[2];

	init_ray(&ray, ctxt->player, x, ctxt->mlx->screen_width);
	perform_dda(&ray, ctxt);
	calc_wall_params(&ray, &line_height, draw_limits,
		ctxt->mlx->screen_height);
	init_draw_params(&p, x, draw_limits[0], draw_limits[1]);
	draw_vertical_line(ctxt, &ray, &p);
}
