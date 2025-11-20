/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rlarbi <rlarbi@student.42nice.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/02 17:40:47 by rlarbi            #+#    #+#             */
/*   Updated: 2025/11/12 18:05:06 by rlarbi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cube.h"
#include "constants.h"
#include "raycast.h"
#include <math.h>
#include <stdio.h>

// Put a pixel of a given color at (x, y) in the mlx image
static void	my_mlx_pixel_put(t_mlx *mlx, int x, int y, int color)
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

// Draw a vertical line at column x from draw_start to draw_end with wall_color
static void	draw_vertical_line(t_context *ctxt, int x, int draw_start,
		int draw_end, int wall_color)
{
	int	y;
	int	ceiling_color;
	int	floor_color;

	ceiling_color = ctxt->game->map_info.ceiling_color;
	floor_color = ctxt->game->map_info.floor_color;
	y = 0;
	while (y < draw_start)
	{
		my_mlx_pixel_put(ctxt->mlx, x, y, ceiling_color);
		++y;
	}
	while (y <= draw_end)
	{
		my_mlx_pixel_put(ctxt->mlx, x, y, wall_color);
		++y;
	}
	while (y < ctxt->mlx->screen_height)
	{
		my_mlx_pixel_put(ctxt->mlx, x, y, floor_color);
		++y;
	}
}

// Initialize ray parameters for a given screen column
static void	init_ray(t_ray *ray, t_player *pl, int x, int screen_w)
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

// Perform the Digital Differential Analyzer (DDA) algorithm for wall detection
static int	perform_dda(t_ray *ray, t_context *ctxt)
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
	}
	return (hit);
}

// Calculate wall rendering parameters based on ray collision
static void	calc_wall_params(t_ray *ray, t_player *pl, int *line_h,
		int *draw_limits, int screen_h)
{
	double	perp_dist;

	if (ray->side == 0)
		perp_dist = (ray->map_x - pl->pos.x
				+ (1 - ray->step_x) / 2.0) / ray->ray_dir_x;
	else
		perp_dist = (ray->map_y - pl->pos.y
				+ (1 - ray->step_y) / 2.0) / ray->ray_dir_y;
	if (perp_dist <= 0.0)
		perp_dist = 0.0001;
	*line_h = (int)(screen_h / perp_dist);
	draw_limits[0] = -(*line_h) / 2 + screen_h / 2;
	draw_limits[1] = (*line_h) / 2 + screen_h / 2;
	if (draw_limits[0] < 0)
		draw_limits[0] = 0;
	if (draw_limits[1] >= screen_h)
		draw_limits[1] = screen_h - 1;
}

// Cast a single ray and render the corresponding vertical stripe (14 lines)
static void	cast_one_ray(t_context *ctxt, int x)
{
	t_ray	ray;
	int		line_height;
	int		draw_limits[2];
	int		wall_color;

	init_ray(&ray, ctxt->player, x, ctxt->mlx->screen_width);
	perform_dda(&ray, ctxt);
	calc_wall_params(&ray, ctxt->player, &line_height, draw_limits,
		ctxt->mlx->screen_height);
	wall_color = 0x00FFFFFF;
	if (ray.side == 1)
		wall_color = 0x007F7F7F;
	draw_vertical_line(ctxt, x, draw_limits[0], draw_limits[1], wall_color);
}

// Draw a cell at (screen_x, screen_y) with size cell_s and color
static void	draw_cell_at(t_context *ctxt, int screen_x, int screen_y,
		int cell_s, int color)
{
	int	px;
	int	py;

	py = 0;
	while (py < cell_s)
	{
		px = 0;
		while (px < cell_s)
		{
			my_mlx_pixel_put(ctxt->mlx, screen_x + px, screen_y + py, color);
			++px;
		}
		++py;
	}
}

// Draw the player position at the center of the minimap
static void	draw_player_center(t_context *ctxt, int center_x, int center_y)
{
	int	px;
	int	py;

	py = -3;
	while (py <= 3)
	{
		px = -3;
		while (px <= 3)
		{
			my_mlx_pixel_put(ctxt->mlx, center_x + px, center_y + py,
				0x00FF0000);
			++px;
		}
		++py;
	}
}

// Get the color of the tile at (tile_x, tile_y)
static int	get_tile_color(t_context *ctxt, int tile_x, int tile_y)
{
	if (tile_x >= 0 && tile_x < ctxt->game->width
		&& tile_y >= 0 && tile_y < ctxt->game->height)
	{
		if (ctxt->game->map[tile_y][tile_x] == '1')
			return (0x00000000);
		else
			return (0x00C0C0C0);
	}
	return (0x00404040);
}

// Render the minimap viewport
static void	render_minimap_viewport(t_context *ctxt, int mm_size, int cell_s)
{
	int	tiles_vis;
	int	tile_x;
	int	tile_y;
	int	start_x;
	int	start_y;
	int	screen_x;
	int	screen_y;

	tiles_vis = mm_size / cell_s;
	start_x = (int)ctxt->player->pos.x - tiles_vis / 2;
	start_y = (int)ctxt->player->pos.y - tiles_vis / 2;
	tile_y = 0;
	while (tile_y < tiles_vis)
	{
		tile_x = 0;
		while (tile_x < tiles_vis)
		{
			screen_x = 20 + tile_x * cell_s;
			screen_y = 20 + tile_y * cell_s;
			draw_cell_at(ctxt, screen_x, screen_y, cell_s,
				get_tile_color(ctxt, start_x + tile_x, start_y + tile_y));
			++tile_x;
		}
		++tile_y;
	}
}

// Draw the border of the minimap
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
			my_mlx_pixel_put(ctxt->mlx, 20 + x, 20 + mm_size - 1 - y, 0x00FFFFFF);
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
			my_mlx_pixel_put(ctxt->mlx, 20 + mm_size - 1 - x, 20 + y, 0x00FFFFFF);
			++x;
		}
		++y;
	}
}

// Draw the minimap with player position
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

// Render the entire scene using raycasting
int	render_raycast(t_context *ctxt)
{
	int	x;

	if (!ctxt || !ctxt->player || !ctxt->mlx || !ctxt->mlx->addr)
		return (ERROR);
	x = 0;
	while (x < ctxt->mlx->screen_width)
	{
		cast_one_ray(ctxt, x);
		++x;
	}
	draw_minimap(ctxt);
	mlx_put_image_to_window(ctxt->mlx->mlx, ctxt->mlx->mlx_win,
		ctxt->mlx->img, 0, 0);
	return (SUCCESS);
}
