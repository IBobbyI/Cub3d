/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast_init.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rlarbi <rlarbi@student.42nice.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/07 17:30:00 by rlarbi            #+#    #+#             */
/*   Updated: 2026/01/04 16:38:12 by rlarbi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cube.h"
#include "raycast.h"
#include <math.h>

/* Initialize ray direction, map position and DDA step distances */
void	init_ray(t_ray *ray, t_player *pl, int x, int screen_w)
{
	ray->camera_x = 2.0 * x / (double)screen_w - 1.0;
	ray->ray_dir_x = pl->dir.x + pl->plane.x * ray->camera_x;
	ray->ray_dir_y = pl->dir.y + pl->plane.y * ray->camera_x;
	ray->map_x = (int)pl->pos.x;
	ray->map_y = (int)pl->pos.y;
	ray->delta_dist_x = fabs(1.0 / ray->ray_dir_x);
	ray->delta_dist_y = fabs(1.0 / ray->ray_dir_y);
	if (ray->ray_dir_x < 0.0)
	{
		ray->step_x = -1;
		ray->side_dist_x = (pl->pos.x - ray->map_x) * ray->delta_dist_x;
	}
	else
	{
		ray->step_x = 1;
		ray->side_dist_x = (ray->map_x + 1.0 - pl->pos.x) * ray->delta_dist_x;
	}
	if (ray->ray_dir_y < 0.0)
	{
		ray->step_y = -1;
		ray->side_dist_y = (pl->pos.y - ray->map_y) * ray->delta_dist_y;
	}
	else
	{
		ray->step_y = 1;
		ray->side_dist_y = (ray->map_y + 1.0 - pl->pos.y) * ray->delta_dist_y;
	}
}

/* Execute DDA algorithm to find wall collision along ray path */
int	perform_dda(t_ray *ray, t_context *ctxt)
{
	int	hit;

	hit = 0;
	while (hit == 0)
	{
		if (ray->side_dist_x < ray->side_dist_y)
		{
			ray->side_dist_x += ray->delta_dist_x;
			ray->map_x += ray->step_x;
			ray->side = 0;
		}
		else
		{
			ray->side_dist_y += ray->delta_dist_y;
			ray->map_y += ray->step_y;
			ray->side = 1;
		}
		if (ray->map_y < 0 || ray->map_x < 0
			|| ray->map_y >= ctxt->game->height
			|| ray->map_x >= ctxt->game->width)
			return (1);
		if (ctxt->game->map[ray->map_y][ray->map_x] == '1')
			hit = 1;
		if (should_door_block(ctxt, ray->map_x, ray->map_y))
			hit = 1;
	}
	return (hit);
}
