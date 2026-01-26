// /* ************************************************************************** */
// /*                                                                            */
// /*                                                        :::      ::::::::   */
// /*   menu_render.c                                      :+:      :+:    :+:   */
// /*                                                    +:+ +:+         +:+     */
// /*   By: rlarbi <rlarbi@student.42nice.fr>          +#+  +:+       +#+        */
// /*                                                +#+#+#+#+#+   +#+           */
// /*   Created: 2025/12/07 17:30:00 by rlarbi            #+#    #+#             */
// /*   Updated: 2025/12/07 18:40:21 by rlarbi           ###   ########.fr       */
// /*                                                                            */
// /* ************************************************************************** */

// #include "cube.h"
// #include "constants.h"

// /* Draw text line at position (x,y) with specified color on window */
// void	draw_menu_line(t_context *ctxt, int x, int y, int color, char *text)
// {
// 	mlx_string_put(ctxt->mlx->mlx, ctxt->mlx->mlx_win, x, y, color, text);
// }

// /* Check if all menu item images are loaded and ready */
// int	items_images_ready(t_context *ctxt)
// {
// 	return (ctxt->menu.img_item_start.img && ctxt->menu.img_item_help.img
// 		&& ctxt->menu.img_item_settings.img && ctxt->menu.img_item_quit.img
// 		&& ctxt->menu.img_selector.img);
// }

// /* Draw main menu options with highlight on selected item */
// void	draw_main_selector(t_context *ctxt, int sel, int x, int y)
// {
// 	if (sel == 0)
// 		draw_menu_line(ctxt, x, y, 0x00FFFFFF, "> Start game");
// 	else
// 		draw_menu_line(ctxt, x, y, 0x00AAAAAA, "  Start game");
// 	if (sel == 1)
// 		draw_menu_line(ctxt, x, y + 24, 0x00FFFFFF, "> Controls/Help");
// 	else
// 		draw_menu_line(ctxt, x, y + 24, 0x00AAAAAA, "  Controls/Help");
// 	if (sel == 2)
// 		draw_menu_line(ctxt, x, y + 48, 0x00FFFFFF, "> Settings");
// 	else
// 		draw_menu_line(ctxt, x, y + 48, 0x00AAAAAA, "  Settings");
// 	if (sel == 3)
// 		draw_menu_line(ctxt, x, y + 72, 0x00FFFFFF, "> Quit");
// 	else
// 		draw_menu_line(ctxt, x, y + 72, 0x00AAAAAA, "  Quit");
// }

// /* Draw texture pack selection menu with highlight on selected item */
// void	draw_start_selector(t_context *ctxt, int sel, int x, int y)
// {
// 	if (sel == 0)
// 		draw_menu_line(ctxt, x, y, 0x00FFFFFF, "> Texture pack 1");
// 	else
// 		draw_menu_line(ctxt, x, y, 0x00AAAAAA, "  Texture pack 1");
// 	if (sel == 1)
// 		draw_menu_line(ctxt, x, y + 24, 0x00FFFFFF, "> Texture pack 2");
// 	else
// 		draw_menu_line(ctxt, x, y + 24, 0x00AAAAAA, "  Texture pack 2");
// 	if (sel == 2)
// 		draw_menu_line(ctxt, x, y + 48, 0x00FFFFFF, "> Texture pack 3");
// 	else
// 		draw_menu_line(ctxt, x, y + 48, 0x00AAAAAA, "  Texture pack 3");
// 	if (sel == 3)
// 		draw_menu_line(ctxt, x, y + 72, 0x00FFFFFF, "> Back");
// 	else
// 		draw_menu_line(ctxt, x, y + 72, 0x00AAAAAA, "  Back");
// }

// /* Display controls/help page with keyboard instructions */
// void	draw_help_page(t_context *ctxt, int x, int y)
// {
// 	draw_menu_line(ctxt, x, y, 0x00FFCC00, "Controls");
// 	draw_menu_line(ctxt, x, y + 24, 0x00CCCCCC, "WASD: Move");
// 	draw_menu_line(ctxt, x, y + 48, 0x00CCCCCC, "Arrows: Look");
// 	draw_menu_line(ctxt, x, y + 72, 0x00CCCCCC, "M: Toggle menu overlay");
// 	draw_menu_line(ctxt, x, y + 120, 0x00FFFFFF, "> Back");
// }
