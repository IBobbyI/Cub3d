/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_mapping.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/13 17:14:05 by rlarbi            #+#    #+#             */
/*   Updated: 2026/01/31 11:05:16 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "config/constants.h"
#include "core/cub3d.h"
#include "rendering/raycast.h"
#include <math.h>

/* Select wall texture based on ray side and direction (NO/SO/WE/EA) */
static t_texture	*select_texture(t_context *ctxt, t_ray *ray)
{
	if (ray->map_y >= 0 && ray->map_y < ctxt->game->height && ray->map_x >= 0
		&& ray->map_x < ctxt->game->width
		&& ctxt->game->map[ray->map_y][ray->map_x] == 'D'
		&& ctxt->game->map_info.door_texture.addr)
		return (&ctxt->game->map_info.door_texture);
	if (ray->map_y >= 0 && ray->map_y < ctxt->game->height && ray->map_x >= 0
		&& ray->map_x < ctxt->game->width
		&& ctxt->game->map[ray->map_y][ray->map_x] == 'A'
		&& ctxt->game->map_info.anim_frames
		&& ctxt->game->map_info.anim_curr_frame < ctxt->game->map_info.anim_frame_count
		&& ctxt->game->map_info.anim_frames[ctxt->game->map_info.anim_curr_frame].addr)
		return (&ctxt->game->map_info.anim_frames[ctxt->game->map_info.anim_curr_frame]);
	if (ray->side == 0)
	{
		if (ray->ray_dir_x > 0)
			return (&ctxt->game->map_info.textures[2]);
		return (&ctxt->game->map_info.textures[3]);
	}
	else
	{
		if (ray->ray_dir_y > 0)
			return (&ctxt->game->map_info.textures[1]);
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

	if (!tex || !tex->addr || tex_x < 0 || tex_x >= tex->width || tex_y < 0
		|| tex_y >= tex->height)
		return (MAGENTA);
	pixel = tex->addr + (tex_y * tex->line_length + tex_x * (tex->bits_per_pixel
				/ 8));
	return (*(int *)pixel);
}

/* Calculate horizontal texture coordinate (x-position on texture) */
static int	calc_texture_x(t_ray *ray, double wall_x, int tex_width)
{
	int	tex_x;

	if ((ray->side == 0 && ray->ray_dir_x > 0) || (ray->side == 1
			&& ray->ray_dir_y < 0))
		wall_x = 1.0 - wall_x;
	tex_x = (int)(wall_x * tex_width) % tex_width;
	return (tex_x);
}

/* Calculate initial texture Y position based on clipping */
static double	calc_initial_tex_pos(t_draw_params *params, double step)
{
	int	pixels_skipped;

	pixels_skipped = params->draw_start - params->unclipped_start;
	return ((double)pixels_skipped * step);
}

/* Clamp texture Y coordinate to valid range */
static int	clamp_tex_y(int tex_y, int tex_height)
{
	if (tex_y >= tex_height)
		return (tex_height - 1);
	if (tex_y < 0)
		return (0);
	return (tex_y);
}

/* Render one column of texture pixels */
static void	render_texture_column(t_context *ctxt, t_texture *tex, int x,
		int tex_x, t_draw_params *params)
{
	double	step;
	double	tex_pos;
	int		y;

	step = (double)tex->height / (double)params->line_height;
	tex_pos = calc_initial_tex_pos(params, step);
	y = params->draw_start;
	while (y <= params->draw_end)
	{
		my_mlx_pixel_put(ctxt->mlx, x, y, get_texture_pixel(tex, tex_x,
				clamp_tex_y((int)tex_pos, tex->height)));
		tex_pos += step;
		y++;
	}
}

/* Draw textured vertical wall column with correct texture mapping */
void	draw_textured_column(t_context *ctxt, t_ray *ray, int x,
		t_draw_params *params)
{
	t_texture	*tex;
	double		wall_x;
	int			tex_x;

	tex = select_texture(ctxt, ray);
	wall_x = calc_wall_x(ray, ctxt->player);
	tex_x = calc_texture_x(ray, wall_x, tex->width);
	render_texture_column(ctxt, tex, x, tex_x, params);
}
