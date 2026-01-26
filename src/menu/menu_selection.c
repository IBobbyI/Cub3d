// /* ************************************************************************** */
// /*                                                                            */
// /*                                                        :::      ::::::::   */
// /*   menu_selection.c                                   :+:      :+:    :+:   */
// /*                                                    +:+ +:+         +:+     */
// /*   By: rlarbi <rlarbi@student.42nice.fr>          +#+  +:+       +#+        */
// /*                                                +#+#+#+#+#+   +#+           */
// /*   Created: 2025/12/07 17:30:00 by rlarbi            #+#    #+#             */
// /*   Updated: 2025/12/07 18:40:23 by rlarbi           ###   ########.fr       */
// /*                                                                            */
// /* ************************************************************************** */

// #include "cube.h"
// #include "constants.h"

// /* Handle selection on main menu page (start, help, settings, quit) */
// int	select_main(t_context *ctxt)
// {
// 	if (ctxt->menu.selected == 0)
// 	{
// 		set_menu_page(ctxt, MENU_START);
// 		return (SUCCESS);
// 	}
// 	if (ctxt->menu.selected == 1)
// 	{
// 		set_menu_page(ctxt, MENU_HELP);
// 		return (SUCCESS);
// 	}
// 	if (ctxt->menu.selected == 2)
// 	{
// 		set_menu_page(ctxt, MENU_SETTINGS);
// 		return (SUCCESS);
// 	}
// 	if (ctxt->menu.selected == 3)
// 		free_structs(ctxt);
// 	return (SUCCESS);
// }

// /* Handle texture pack selection and start game or go back */
// int	select_start(t_context *ctxt)
// {
// 	if (ctxt->menu.selected == 0)
// 	{
// 		ctxt->texture_pack = 0;
// 		return (attempt_start_game(ctxt));
// 	}
// 	if (ctxt->menu.selected == 1)
// 	{
// 		ctxt->texture_pack = 1;
// 		return (attempt_start_game(ctxt));
// 	}
// 	if (ctxt->menu.selected == 2)
// 	{
// 		ctxt->texture_pack = 2;
// 		return (attempt_start_game(ctxt));
// 	}
// 	if (ctxt->menu.selected == 3)
// 	{
// 		set_menu_page(ctxt, MENU_MAIN);
// 		return (SUCCESS);
// 	}
// 	return (SUCCESS);
// }

// /* Execute selection action based on current menu page */
// int	select_current(t_context *ctxt)
// {
// 	if (ctxt->menu.page == MENU_MAIN)
// 		return (select_main(ctxt));
// 	if (ctxt->menu.page == MENU_START)
// 		return (select_start(ctxt));
// 	if (ctxt->menu.page == MENU_HELP)
// 		return (select_help_or_settings(ctxt));
// 	if (ctxt->menu.page == MENU_SETTINGS)
// 		return (select_help_or_settings(ctxt));
// 	return (SUCCESS);
// }
