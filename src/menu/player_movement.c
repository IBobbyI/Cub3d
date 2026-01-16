/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_movement.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rlarbi <rlarbi@student.42nice.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/07 17:30:00 by rlarbi            #+#    #+#             */
/*   Updated: 2026/01/04 16:38:12 by rlarbi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cube.h"

/* Check if position is safe with minimum wall distance */
static int	is_position_safe(t_context *ctxt, double x, double y)
{
	double	margin;
	int		check_x;
	int		check_y;
	int		i;
	int		j;

	margin = 0.3;
	i = -1;
	while (i <= 1)
	{
		j = -1;
		while (j <= 1)
		{
			check_x = (int)(x + i * margin);
			check_y = (int)(y + j * margin);
			if (check_x < 0 || check_y < 0
				|| check_y >= ctxt->game->height
				|| check_x >= ctxt->game->width
				|| ctxt->game->map[check_y][check_x] == '1')
				return (0);
			if (should_door_block(ctxt, check_x, check_y))
				return (0);
			j++;
		}
		i++;
	}
	return (1);
}

/* Move player forward/backward if no wall collision */
void	move_forward_backward(t_context *ctxt, t_player *pl)
{
	double	new_x;
	double	new_y;

	if (pl->moving_forward)
	{
		new_x = pl->pos.x + pl->dir.x * pl->move_speed;
		new_y = pl->pos.y + pl->dir.y * pl->move_speed;
		if (is_position_safe(ctxt, new_x, new_y))
		{
			pl->pos.x = new_x;
			pl->pos.y = new_y;
		}
	}
	if (pl->moving_backward)
	{
		new_x = pl->pos.x - pl->dir.x * pl->move_speed;
		new_y = pl->pos.y - pl->dir.y * pl->move_speed;
		if (is_position_safe(ctxt, new_x, new_y))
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
		if (is_position_safe(ctxt, new_x, new_y))
		{
			pl->pos.x = new_x;
			pl->pos.y = new_y;
		}
	}
	if (pl->moving_right)
	{
		new_x = pl->pos.x + pl->plane.x * pl->move_speed;
		new_y = pl->pos.y + pl->plane.y * pl->move_speed;
		if (is_position_safe(ctxt, new_x, new_y))
		{
			pl->pos.x = new_x;
			pl->pos.y = new_y;
		}
	}
}
