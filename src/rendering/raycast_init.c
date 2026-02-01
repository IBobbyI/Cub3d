/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast_init.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/07 17:30:00 by rlarbi            #+#    #+#             */
/*   Updated: 2026/02/01 16:04:40 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <math.h>

#include "core/cub3d.h"
#include "rendering/raycast.h"
#include "game/game.h"

static void	calculate_delta_distances(t_ray *ray)
{
	if (ray->ray_dir_x == 0)
		ray->delta_dist_x = 1e30;
	else
		ray->delta_dist_x = fabs(1.0 / ray->ray_dir_x);
	if (ray->ray_dir_y == 0)
		ray->delta_dist_y = 1e30;
	else
		ray->delta_dist_y = fabs(1.0 / ray->ray_dir_y);
}

static void	setup_step_and_side_dist_x(t_ray *ray, t_player *pl)
{
	if (ray->ray_dir_x < 0)
	{
		ray->step_x = -1;
		ray->side_dist_x = (pl->pos.x - ray->map_x) * ray->delta_dist_x;
	}
	else
	{
		ray->step_x = 1;
		ray->side_dist_x = (ray->map_x + 1.0 - pl->pos.x) * ray->delta_dist_x;
	}
}

static void	setup_step_and_side_dist_y(t_ray *ray, t_player *pl)
{
	if (ray->ray_dir_y < 0)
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

void	init_ray(t_ray *ray, t_player *pl, int x, int screen_w)
{
	ray->camera_x = 2.0 * x / (double)screen_w - 1.0;
	ray->ray_dir_x = pl->dir.x + pl->plane.x * ray->camera_x;
	ray->ray_dir_y = pl->dir.y + pl->plane.y * ray->camera_x;
	ray->map_x = (int)pl->pos.x;
	ray->map_y = (int)pl->pos.y;
	calculate_delta_distances(ray);
	setup_step_and_side_dist_x(ray, pl);
	setup_step_and_side_dist_y(ray, pl);
}

static int	check_hit_condition(t_context *ctxt, t_ray *ray)
{
	if (ray->map_y < 0 || ray->map_x < 0
		|| ray->map_y >= ctxt->game->height
		|| ray->map_x >= ctxt->game->width)
		return (1);
	if (ctxt->game->map[ray->map_y][ray->map_x] == '1')
		return (1);
	if (ctxt->game->map[ray->map_y][ray->map_x] == 'A')
		return (1);
	if (should_door_block(ctxt, ray->map_x, ray->map_y))
		return (1);
	return (0);
}

static void	perform_dda_step(t_ray *ray)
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
}

int	perform_dda(t_ray *ray, t_context *ctxt)
{
	int	hit;

	hit = 0;
	while (hit == 0)
	{
		perform_dda_step(ray);
		hit = check_hit_condition(ctxt, ray);
	}
	return (hit);
}
