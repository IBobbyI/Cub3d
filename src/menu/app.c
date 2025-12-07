/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   app.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 15:29:10 by boschwie          #+#    #+#             */
/*   Updated: 2025/10/07 15:29:10 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <math.h>

#include "cube.h"
#include "constants.h"

// Handle menu keys
static int	handle_menu_keys(t_context *ctxt, int key)
{
	return (menu_handle_key(ctxt, key));
}

// Handle system keys like ESC and M
static int	handle_system_keys(int key, t_context *ctxt)
{
	if (key == ESC)
	{
		free_structs(ctxt);
		return (SUCCESS);
	}
	if (key == KEY_M)
	{
		toggle_menu(ctxt);
		return (SUCCESS);
	}
	return (-1);
}

// Handle movement keys
static int	handle_movement_keys(int key, t_player *player)
{
	if (key == UP || key == ARR_UP)
		player->moving_forward = 1;
	else if (key == DOWN || key == ARR_DOWN)
		player->moving_backward = 1;
	else if (key == LEFT)
		player->moving_left = 1;
	else if (key == RIGHT)
		player->moving_right = 1;
	else if (key == ARR_LEFT)
		player->turning_left = 1;
	else if (key == ARR_RIGHT)
		player->turning_right = 1;
	else
		return (-1);
	return (SUCCESS);
}

// Key press handler
int	key_handler(int key, t_context *ctxt)
{
	int	result;

	result = handle_system_keys(key, ctxt);
	if (result != -1)
		return (result);
	if (ctxt->state == APP_MENU
		|| (ctxt->state == APP_PAUSED && ctxt->menu.open))
		return (handle_menu_keys(ctxt, key));
	if (!ctxt->player)
		return (SUCCESS);
	result = handle_movement_keys(key, ctxt->player);
	if (result == -1)
		printf("Pressed [%d]\n", key);
	return (SUCCESS);
}

// Key release handler
int	key_release_handler(int key, t_context *ctxt)
{
	if (!ctxt || !ctxt->player)
		return (SUCCESS);
	if (key == UP || key == ARR_UP)
		ctxt->player->moving_forward = 0;
	else if (key == DOWN || key == ARR_DOWN)
		ctxt->player->moving_backward = 0;
	else if (key == LEFT)
		ctxt->player->moving_left = 0;
	else if (key == RIGHT)
		ctxt->player->moving_right = 0;
	else if (key == ARR_LEFT)
		ctxt->player->turning_left = 0;
	else if (key == ARR_RIGHT)
		ctxt->player->turning_right = 0;
	return (SUCCESS);
}

// Handle forward and backward movement
static void	move_forward_backward(t_context *ctxt, t_player *pl)
{
	double	new_x;
	double	new_y;

	if (pl->moving_forward)
	{
		new_x = pl->pos.x + pl->dir.x * pl->move_speed;
		new_y = pl->pos.y + pl->dir.y * pl->move_speed;
		if (ctxt->game->map[(int)new_y][(int)new_x] != '1')
		{
			pl->pos.x = new_x;
			pl->pos.y = new_y;
		}
	}
	if (pl->moving_backward)
	{
		new_x = pl->pos.x - pl->dir.x * pl->move_speed;
		new_y = pl->pos.y - pl->dir.y * pl->move_speed;
		if (ctxt->game->map[(int)new_y][(int)new_x] != '1')
		{
			pl->pos.x = new_x;
			pl->pos.y = new_y;
		}
	}
}

// Handle strafing left/right movement
static void	move_left_right(t_context *ctxt, t_player *pl)
{
	double	new_x;
	double	new_y;

	if (pl->moving_left)
	{
		new_x = pl->pos.x - pl->plane.x * pl->move_speed;
		new_y = pl->pos.y - pl->plane.y * pl->move_speed;
		if (ctxt->game->map[(int)new_y][(int)new_x] != '1')
		{
			pl->pos.x = new_x;
			pl->pos.y = new_y;
		}
	}
	if (pl->moving_right)
	{
		new_x = pl->pos.x + pl->plane.x * pl->move_speed;
		new_y = pl->pos.y + pl->plane.y * pl->move_speed;
		if (ctxt->game->map[(int)new_y][(int)new_x] != '1')
		{
			pl->pos.x = new_x;
			pl->pos.y = new_y;
		}
	}
}

// Rotate player by a given angle
static void	rotate_player(t_player *pl, double angle)
{
	double	old_dir_x;
	double	old_plane_x;

	old_dir_x = pl->dir.x;
	pl->dir.x = pl->dir.x * cos(angle) - pl->dir.y * sin(angle);
	pl->dir.y = old_dir_x * sin(angle) + pl->dir.y * cos(angle);
	old_plane_x = pl->plane.x;
	pl->plane.x = pl->plane.x * cos(angle) - pl->plane.y * sin(angle);
	pl->plane.y = old_plane_x * sin(angle) + pl->plane.y * cos(angle);
}

// Handle mouse rotation
int	mouse_motion_handler(int x, int y, t_context *ctxt)
{
	int		delta_x;
	double	rotation_angle;
	int		center_x;
	int		center_y;

	(void)y;
	if (!ctxt || !ctxt->player)
		return (SUCCESS);
	if (ctxt->state != APP_PLAYING)
		return (SUCCESS);
	center_x = ctxt->mlx->screen_width / 2;
	center_y = ctxt->mlx->screen_height / 2;
	if (ctxt->player->mouse_x == -1)
	{
		ctxt->player->mouse_x = center_x;
		ctxt->player->mouse_y = center_y;
		mlx_mouse_move(ctxt->mlx->mlx, ctxt->mlx->mlx_win, center_x, center_y);
		return (SUCCESS);
	}
	delta_x = x - center_x;
	if (delta_x != 0)
	{
		rotation_angle = delta_x * ctxt->player->mouse_sensitivity;
		rotate_player(ctxt->player, rotation_angle);
		mlx_mouse_move(ctxt->mlx->mlx, ctxt->mlx->mlx_win, center_x, center_y);
	}
	ctxt->player->mouse_x = center_x;
	ctxt->player->mouse_y = center_y;
	return (SUCCESS);
}

// Apply rotation based on player input
static void	apply_rotation(t_player *pl)
{
	if (pl->turning_left)
		rotate_player(pl, -pl->rot_speed);
	if (pl->turning_right)
		rotate_player(pl, pl->rot_speed);
}

// Main application loop
static void	apply_movement(t_context *ctxt)
{
	t_player	*pl;

	if (!ctxt->player || !ctxt->game || !ctxt->game->map)
		return ;
	pl = ctxt->player;
	move_forward_backward(ctxt, pl);
	move_left_right(ctxt, pl);
	apply_rotation(pl);
}

int	app_loop(t_context *ctxt)
{
	static int	frame_count = 0;

	if (++frame_count % 2 != 0)
		return (SUCCESS);
	if (ctxt->state == APP_MENU || (ctxt->state == APP_PAUSED
			&& ctxt->menu.open))
		return (render_menu(ctxt));
	apply_movement(ctxt);
	return (render_game(ctxt));
}
