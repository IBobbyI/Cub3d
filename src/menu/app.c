/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   app.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rlarbi <rlarbi@student.42nice.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/07 17:30:00 by rlarbi            #+#    #+#             */
/*   Updated: 2025/12/07 17:45:06 by rlarbi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cube.h"
#include "constants.h"

/* Apply player movement and rotation based on current input state */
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

/* Main application loop - render menu or game based on state */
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
