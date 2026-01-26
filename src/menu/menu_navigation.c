// /* ************************************************************************** */
// /*                                                                            */
// /*                                                        :::      ::::::::   */
// /*   menu_navigation.c                                  :+:      :+:    :+:   */
// /*                                                    +:+ +:+         +:+     */
// /*   By: rlarbi <rlarbi@student.42nice.fr>          +#+  +:+       +#+        */
// /*                                                +#+#+#+#+#+   +#+           */
// /*   Created: 2025/12/07 17:30:00 by rlarbi            #+#    #+#             */
// /*   Updated: 2025/12/07 18:40:21 by rlarbi           ###   ########.fr       */
// /*                                                                            */
// /* ************************************************************************** */

// #include "cube.h"
// #include "constants.h"

// /* Move menu selection up, wrap to bottom if at top */
// void	move_selection_up(t_context *ctxt)
// {
// 	int	max;

// 	max = 0;
// 	if (ctxt->menu.page == MENU_MAIN)
// 		max = 3;
// 	else if (ctxt->menu.page == MENU_START)
// 		max = 3;
// 	else if (ctxt->menu.page == MENU_HELP)
// 		max = 0;
// 	else if (ctxt->menu.page == MENU_SETTINGS)
// 		max = 0;
// 	if (ctxt->menu.selected > 0)
// 		ctxt->menu.selected = ctxt->menu.selected - 1;
// 	else
// 		ctxt->menu.selected = max;
// }

// /* Move menu selection down, wrap to top if at bottom */
// void	move_selection_down(t_context *ctxt)
// {
// 	int	max;

// 	max = 0;
// 	if (ctxt->menu.page == MENU_MAIN)
// 		max = 3;
// 	else if (ctxt->menu.page == MENU_START)
// 		max = 3;
// 	else if (ctxt->menu.page == MENU_HELP)
// 		max = 0;
// 	else if (ctxt->menu.page == MENU_SETTINGS)
// 		max = 0;
// 	if (ctxt->menu.selected < max)
// 		ctxt->menu.selected = ctxt->menu.selected + 1;
// 	else
// 		ctxt->menu.selected = 0;
// }

// /* Change menu page and reset selection to first item */
// void	set_menu_page(t_context *ctxt, t_menu_page page)
// {
// 	ctxt->menu.page = page;
// 	ctxt->menu.selected = 0;
// }

// /* Return to main menu from help or settings page */
// int	select_help_or_settings(t_context *ctxt)
// {
// 	set_menu_page(ctxt, MENU_MAIN);
// 	return (SUCCESS);
// }

// /* Handle menu navigation keys: arrows to move, Enter to select */
// int	menu_handle_key(t_context *ctxt, int key)
// {
// 	if (key == ARR_UP || key == UP)
// 		move_selection_up(ctxt);
// 	else if (key == ARR_DOWN || key == DOWN)
// 		move_selection_down(ctxt);
// 	else if (key == ENTER)
// 		return (select_current(ctxt));
// 	return (SUCCESS);
// }
