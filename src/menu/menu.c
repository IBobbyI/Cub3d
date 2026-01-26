// /* ************************************************************************** */
// /*                                                                            */
// /*                                                        :::      ::::::::   */
// /*   menu.c                                             :+:      :+:    :+:   */
// /*                                                    +:+ +:+         +:+     */
// /*   By: rlarbi <rlarbi@student.42nice.fr>          +#+  +:+       +#+        */
// /*                                                +#+#+#+#+#+   +#+           */
// /*   Created: 2025/12/07 17:30:00 by rlarbi            #+#    #+#             */
// /*   Updated: 2025/12/07 17:46:52 by rlarbi           ###   ########.fr       */
// /*                                                                            */
// /* ************************************************************************** */

// #include "cube.h"
// #include "constants.h"

// /* Draw settings page with placeholder text and back option */
// static void	draw_settings_page(t_context *ctxt, int x, int y)
// {
// 	draw_menu_line(ctxt, x, y, 0x00FFCC00, "Settings");
// 	draw_menu_line(ctxt, x, y + 24, 0x00888888, "(placeholder)");
// 	draw_menu_line(ctxt, x, y + 72, 0x00FFFFFF, "> Back");
// }

// /* Draw main menu using XPM images with selector on current choice */
// /**
//  * Divide this function in two separate modules to fit the norm
//  */
// static void	draw_main_selector_images(t_context *ctxt, int sel,
// 	int x_hint, int y_start)
// {
// 	const int	sizes[4][2] = {{ctxt->menu.img_item_start.width,
// 		ctxt->menu.img_item_start.height}, {ctxt->menu.img_item_help.width,
// 		ctxt->menu.img_item_help.height}, {ctxt->menu.img_item_settings.width,
// 		ctxt->menu.img_item_settings.height}, {ctxt->menu.img_item_quit.width,
// 		ctxt->menu.img_item_quit.height}};
// 	int			max_w;
// 	int			i;
// 	int			ys[4];

// 	(void)x_hint;
// 	max_w = sizes[0][0];
// 	i = 1;
// 	while (i < 4)
// 	{
// 		if (sizes[i][0] > max_w)
// 			max_w = sizes[i][0];
// 		i++;
// 	}
// 	i = 0;
// 	while (i < 4)
// 	{
// 		ys[i] = y_start + (i > 0) * (sizes[i - (i > 0)][1] + 24);
// 		y_start = ys[i];
// 		i++;
// 	}
// 	draw_texture(ctxt, &ctxt->menu.img_item_start, (WDW_WIDTH - max_w) / 2, ys[0]);
// 	draw_texture(ctxt, &ctxt->menu.img_item_help, (WDW_WIDTH - max_w) / 2, ys[1]);
// 	draw_texture(ctxt, &ctxt->menu.img_item_settings, (WDW_WIDTH - max_w) / 2, ys[2]);
// 	draw_texture(ctxt, &ctxt->menu.img_item_quit, (WDW_WIDTH - max_w) / 2, ys[3]);
// 	draw_texture(ctxt, &ctxt->menu.img_selector, (WDW_WIDTH - max_w) / 2
// 		- ctxt->menu.img_selector.width - 24, ys[sel]
// 		+ (sizes[sel][1] - ctxt->menu.img_selector.height) / 2);
// }

// /* Render current menu page content based on active page */
// static void	render_menu_content(t_context *ctxt, int left, int top_menu,
// 	int start_y)
// {
// 	if (ctxt->menu.page == MENU_MAIN)
// 	{
// 		if (items_images_ready(ctxt))
// 			draw_main_selector_images(ctxt, ctxt->menu.selected,
// 				WDW_WIDTH / 2, start_y);
// 		else
// 			draw_main_selector(ctxt, ctxt->menu.selected, left, top_menu);
// 	}
// 	else if (ctxt->menu.page == MENU_START)
// 		draw_start_selector(ctxt, ctxt->menu.selected, left, top_menu);
// 	else if (ctxt->menu.page == MENU_HELP)
// 		draw_help_page(ctxt, left, top_menu);
// 	else if (ctxt->menu.page == MENU_SETTINGS)
// 		draw_settings_page(ctxt, left, top_menu);
// }

// /* Main menu render function: draw background, title and content */
// int	render_menu(t_context *ctxt)
// {
// 	int	params[5];

// 	params[0] = WDW_WIDTH;
// 	params[1] = WDW_HEIGHT;
// 	params[2] = params[0] / 10;
// 	params[3] = params[1] / 12;
// 	params[4] = params[1] / 6;
// 	mlx_clear_window(ctxt->mlx->mlx, ctxt->mlx->mlx_win);
// 	if (ctxt->menu.img_bg.img)
// 		draw_texture(ctxt, &ctxt->menu.img_bg, 0, 0);
// 	if (ctxt->menu.img_title.img)
// 		draw_texture(ctxt, &ctxt->menu.img_title,
// 			(params[0] - ctxt->menu.img_title.width) / 2, params[3]);
// 	else
// 		draw_menu_line(ctxt, params[2], params[3], 0x00FFCC00, "Cub3D - Menu");
// 	if (ctxt->menu.img_title.img)
// 		params[4] = params[3] + ctxt->menu.img_title.height + 32;
// 	render_menu_content(ctxt, params[2], params[4], params[4]);
// 	return (SUCCESS);
// }
