// /* ************************************************************************** */
// /*                                                                            */
// /*                                                        :::      ::::::::   */
// /*   menu_state.c                                       :+:      :+:    :+:   */
// /*                                                    +:+ +:+         +:+     */
// /*   By: rlarbi <rlarbi@student.42nice.fr>          +#+  +:+       +#+        */
// /*                                                +#+#+#+#+#+   +#+           */
// /*   Created: 2025/12/07 17:30:00 by rlarbi            #+#    #+#             */
// /*   Updated: 2025/12/07 18:40:16 by rlarbi           ###   ########.fr       */
// /*                                                                            */
// /* ************************************************************************** */

// #include "cube.h"

// /* Open menu and pause game if currently playing */
// void	open_menu(t_context *ctxt)
// {
// 	ctxt->menu.open = 1;
// 	if (ctxt->state == APP_PLAYING)
// 		ctxt->state = APP_PAUSED;
// }

// /* Close menu and resume game state */
// void	close_menu(t_context *ctxt)
// {
// 	ctxt->menu.open = 0;
// 	if (ctxt->state == APP_MENU)
// 		ctxt->state = APP_PLAYING;
// 	if (ctxt->state == APP_PAUSED)
// 		ctxt->state = APP_PLAYING;
// }

// /* Reset player mouse position to initial state (-1, -1) */
// void	reset_mouse_state(t_context *ctxt)
// {
// 	if (ctxt->player)
// 	{
// 		ctxt->player->mouse_x = -1;
// 		ctxt->player->mouse_y = -1;
// 	}
// }

// /* Toggle menu open/close and manage mouse cursor visibility */
// void	toggle_menu(t_context *ctxt)
// {
// 	if (ctxt->menu.open)
// 	{
// 		close_menu(ctxt);
// 		mlx_mouse_hide(ctxt->mlx->mlx, ctxt->mlx->mlx_win);
// 		reset_mouse_state(ctxt);
// 	}
// 	else
// 	{
// 		open_menu(ctxt);
// 		mlx_mouse_show(ctxt->mlx->mlx, ctxt->mlx->mlx_win);
// 	}
// }
