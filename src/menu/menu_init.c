// /* ************************************************************************** */
// /*                                                                            */
// /*                                                        :::      ::::::::   */
// /*   menu_init.c                                        :+:      :+:    :+:   */
// /*                                                    +:+ +:+         +:+     */
// /*   By: rlarbi <rlarbi@student.42nice.fr>          +#+  +:+       +#+        */
// /*                                                +#+#+#+#+#+   +#+           */
// /*   Created: 2025/12/07 17:30:00 by rlarbi            #+#    #+#             */
// /*   Updated: 2025/12/07 18:40:20 by rlarbi           ###   ########.fr       */
// /*                                                                            */
// /* ************************************************************************** */

// #include "cube.h"
// #include "constants.h"
// #include "textures.h"

// /* Load all XPM images for menu (background, title, items, selector) */
// static int	load_menu_images(t_context *ctxt)
// {
// 	int	ok;

// 	ok = SUCCESS;
// 	if (load_xpm_into_texture(ctxt->mlx, MENU_BG, &ctxt->menu.img_bg) == ERROR)
// 		ok = ERROR;
// 	if (load_xpm_into_texture(ctxt->mlx, MENU_TITLE, &ctxt->menu.img_title)
// 		== ERROR)
// 		ok = ERROR;
// 	if (load_xpm_into_texture(ctxt->mlx, MENU_ITEM_START,
// 			&ctxt->menu.img_item_start) == ERROR)
// 		ok = ERROR;
// 	if (load_xpm_into_texture(ctxt->mlx, MENU_ITEM_HELP,
// 			&ctxt->menu.img_item_help) == ERROR)
// 		ok = ERROR;
// 	if (load_xpm_into_texture(ctxt->mlx, MENU_ITEM_SET,
// 			&ctxt->menu.img_item_settings) == ERROR)
// 		ok = ERROR;
// 	if (load_xpm_into_texture(ctxt->mlx, MENU_ITEM_QUIT,
// 			&ctxt->menu.img_item_quit) == ERROR)
// 		ok = ERROR;
// 	if (load_xpm_into_texture(ctxt->mlx, MENU_SELECTOR,
// 			&ctxt->menu.img_selector) == ERROR)
// 		ok = ERROR;
// 	return (ok);
// }

// /* Initialize menu state: open, page=MAIN, selection=0, load images */
// int	init_menu(t_context *ctxt)
// {
// 	ctxt->menu.open = 1;
// 	ctxt->menu.selected = 0;
// 	ctxt->menu.page = MENU_MAIN;
// 	ctxt->state = APP_MENU;
// 	ctxt->texture_pack = 0;
// 	load_menu_images(ctxt);
// 	return (SUCCESS);
// }
