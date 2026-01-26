/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_mapping.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/13 17:14:05 by rlarbi            #+#    #+#             */
/*   Updated: 2026/01/26 10:18:32 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cube.h"
#include "raycast.h"
#include "constants.h"
#include <math.h>

/* Select wall texture based on ray side and direction (NO/SO/WE/EA) */
static t_texture	*select_texture(t_context *ctxt, t_ray *ray, int side,
		double ray_dir_x, double ray_dir_y)
{
	if (ray->map_y >= 0 && ray->map_y < ctxt->game->height
		&& ray->map_x >= 0 && ray->map_x < ctxt->game->width
		&& ctxt->game->map[ray->map_y][ray->map_x] == 'D'
		&& ctxt->game->map_info.door_texture.addr)
		return (&ctxt->game->map_info.door_texture);
	if (side == 0)
	{
		if (ray_dir_x > 0)
			return (&ctxt->game->map_info.textures[2]);
		else
			return (&ctxt->game->map_info.textures[3]);
	}
	else
	{
		if (ray_dir_y > 0)
			return (&ctxt->game->map_info.textures[1]);
		else
			return (&ctxt->game->map_info.textures[0]);
	}
}

/* Calculate exact wall hit position for texture mapping */
static double	calc_wall_x(t_ray *ray, t_player *pl)
{
	double	wall_x;
	double	perp_wall_dist;

	if (ray->side == 0)
	{
		perp_wall_dist = ray->side_dist_x - ray->delta_dist_x;
		wall_x = pl->pos.y + perp_wall_dist * ray->ray_dir_y;
	}
	else
	{
		perp_wall_dist = ray->side_dist_y - ray->delta_dist_y;
		wall_x = pl->pos.x + perp_wall_dist * ray->ray_dir_x;
	}
	wall_x = wall_x - floor(wall_x);
	return (wall_x);
}

/* Get pixel color from texture at coordinates (tex_x, tex_y) */
static int	get_texture_pixel(t_texture *tex, int tex_x, int tex_y)
{
	char	*pixel;

	if (!tex || !tex->addr || tex_x < 0 || tex_x >= tex->width
		|| tex_y < 0 || tex_y >= tex->height)
		return (MAGENTA);
	pixel = tex->addr + (tex_y * tex->line_length
			+ tex_x * (tex->bits_per_pixel / 8));
	return (*(int *)pixel);
}

/* Draw textured vertical wall column with correct texture mapping */
void	draw_textured_column(t_context *ctxt, t_ray *ray, int x,
		int *draw_limits)
{
	t_texture	*tex;
	double		wall_x;
	int			tex_x;
	int			y;
	int			tex_y;
	double		step;
	double		tex_pos;
	int			line_height;

	tex = select_texture(ctxt, ray, ray->side, ray->ray_dir_x, ray->ray_dir_y);
	wall_x = calc_wall_x(ray, ctxt->player);
	if ((ray->side == 0 && ray->ray_dir_x > 0)
		|| (ray->side == 1 && ray->ray_dir_y < 0))
		wall_x = 1.0 - wall_x;
	tex_x = (int)(wall_x * tex->width) % tex->width;
	line_height = draw_limits[1] - draw_limits[0] + 1;
	step = (double)tex->height / (double)line_height;
	tex_pos = 0;
	y = draw_limits[0];
	if (y < 0)
	{
		tex_pos = (0 - draw_limits[0]) * step;
		y = 0;
	}
	while (y <= draw_limits[1])
	{
		tex_y = (int)tex_pos % tex->height;
		if (tex_y < 0)
			tex_y += tex->height;
		tex_pos += step;
		my_mlx_pixel_put(ctxt->mlx, x, y, get_texture_pixel(tex, tex_x, tex_y));
		++y;
	}
}
