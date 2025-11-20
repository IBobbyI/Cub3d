/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_mapping.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rlarbi <rlarbi@student.42nice.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/13 17:14:05 by rlarbi            #+#    #+#             */
/*   Updated: 2025/11/12 18:04:38 by rlarbi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

// #include "cube.h"
// #include "raycast.h"

// static t_texture	*select_texture(t_context *ctxt, int side, double ray_dir_x,
// 		double ray_dir_y)
// {
// 	if (side == 0)
// 	{
// 		if (ray_dir_x > 0)
// 			return (&ctxt->game->map_info.texures[2]);
// 		else
// 			return (&ctxt->game->map_info.texures[3]);
// 	}
// 	else
// 	{
// 		if (ray_dir_y > 0)
// 			return (&ctxt->game->map_info.texures[1]);
// 		else
// 			return (&ctxt->game->map_info.texures[0]);
// 	}
// }

// static double	calc_wall_x(t_ray *ray, t_player *pl)
// {
// 	double	wall_x;

// 	if (ray->side == 0)
// 		wall_x = pl->pos.y + ((ray->map_x - pl->pos.x
// 					+ (1 - ray->step_x) / 2.0) / ray->ray_dir_x) * ray->ray_dir_y;
// 	else
// 		wall_x = pl->pos.x + ((ray->map_y - pl->pos.y
// 					+ (1 - ray->step_y) / 2.0) / ray->ray_dir_y) * ray->ray_dir_x;
// 	wall_x -= (int)wall_x;
// 	return (wall_x);
// }

// static int	get_texture_pixel(t_texture *tex, int tex_x, int tex_y)
// {
// 	char	*pixel;

// 	if (!tex || !tex->addr || tex_x < 0 || tex_x >= tex->width
// 		|| tex_y < 0 || tex_y >= tex->height)
// 		return (0x00FF00FF);
// 	pixel = tex->addr + (tex_y * tex->line_length
// 			+ tex_x * (tex->bits_per_pixel / 8));
// 	return (*(int *)pixel);
// }

// void	draw_textured_column(t_context *ctxt, t_ray *ray, int x,
// 		int *draw_limits)
// {
// 	t_texture	*tex;
// 	double		wall_x;
// 	int			tex_x;
// 	int			y;
// 	int			tex_y;
// 	double		step;
// 	double		tex_pos;

// 	tex = select_texture(ctxt, ray->side, ray->ray_dir_x, ray->ray_dir_y);
// 	wall_x = calc_wall_x(ray, ctxt->player);
// 	tex_x = (int)(wall_x * (double)tex->width);
// 	if ((ray->side == 0 && ray->ray_dir_x > 0)
// 		|| (ray->side == 1 && ray->ray_dir_y < 0))
// 		tex_x = tex->width - tex_x - 1;
// 	step = 1.0 * tex->height / (draw_limits[1] - draw_limits[0]);
// 	tex_pos = (draw_limits[0] - ctxt->mlx->screen_height / 2
// 			+ (draw_limits[1] - draw_limits[0]) / 2) * step;
// 	y = draw_limits[0];
// 	while (y <= draw_limits[1])
// 	{
// 		tex_y = (int)tex_pos & (tex->height - 1);
// 		tex_pos += step;
// 		my_mlx_pixel_put(ctxt->mlx, x, y, get_texture_pixel(tex, tex_x, tex_y));
// 		++y;
// 	}
// }
