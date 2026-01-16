/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input_handlers.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rlarbi <rlarbi@student.42nice.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/07 17:30:00 by rlarbi            #+#    #+#             */
/*   Updated: 2026/01/04 16:38:12 by rlarbi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <stdlib.h>
#include "cube.h"
#include "constants.h"

/* Forward menu key input to menu handler */
static int	handle_menu_keys(t_context *ctxt, int key)
{
	return (menu_handle_key(ctxt, key));
}

/* Handle system-wide keys: ESC to quit, M to toggle menu */
static int	handle_system_keys(int key, t_context *ctxt)
{
	if (key == ESC || key == 65513)
	{
		free_structs(ctxt);
		exit(0);
	}
	if (key == KEY_M)
	{
		toggle_menu(ctxt);
		return (SUCCESS);
	}
	return (-1);
}

/* Set player movement flags based on pressed key */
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
	else if (key == KEY_E)
		player->action_key = 1;
	else
		return (-1);
	return (SUCCESS);
}

/* Main key press handler: route to system, menu or movement handlers */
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

/* Clear player movement flags when key is released */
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
	else if (key == KEY_E)
		ctxt->player->action_key = 0;
	return (SUCCESS);
}
