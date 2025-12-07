/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_movement.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rlarbi <rlarbi@student.42nice.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/07 17:30:00 by rlarbi            #+#    #+#             */
/*   Updated: 2025/12/07 17:47:35 by rlarbi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cube.h"

/* Move player forward/backward if no wall collision */
void	move_forward_backward(t_context *ctxt, t_player *pl)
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

/* Strafe player left/right if no wall collision */
void	move_left_right(t_context *ctxt, t_player *pl)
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
