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

#include "cube.h"
#include "constants.h"

static int	handle_menu_keys(t_context *ctxt, int key)
{
	extern int	menu_handle_key(t_context *, int);

	return (menu_handle_key(ctxt, key));
}

int	key_handler(int key, t_context *ctxt)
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
	if (ctxt->state == APP_MENU
		|| (ctxt->state == APP_PAUSED && ctxt->menu.open))
		return (handle_menu_keys(ctxt, key));
	if (key == UP || key == ARR_UP)
		printf("Pressed [UP]\n");
	else if (key == DOWN || key == ARR_DOWN)
		printf("Pressed [DOWN]\n");
	else if (key == LEFT || key == ARR_LEFT)
		printf("Pressed [LEFT]\n");
	else if (key == RIGHT || key == ARR_RIGHT)
		printf("Pressed [RIGHT]\n");
	else
		printf("Pressed [%d]\n", key);
	return (SUCCESS);
}

int	app_loop(t_context *ctxt)
{
	if (ctxt->state == APP_MENU)
		return (render_menu(ctxt));
	if (ctxt->state == APP_PAUSED && ctxt->menu.open)
		return (render_menu(ctxt));
	return (render_game(ctxt));
}
