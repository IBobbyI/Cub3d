/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   menu.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 15:26:31 by boschwie          #+#    #+#             */
/*   Updated: 2025/10/07 15:26:31 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <stdio.h>
#include "cube.h"
#include "constants.h"
#include "helpers.h"
#include "textures.h"

static void	draw_menu_line(t_context *ctxt, int x, int y, int color, char *text)
{
	mlx_string_put(ctxt->mlx->mlx, ctxt->mlx->mlx_win, x, y, color, text);
}

static int	load_menu_images(t_context *ctxt)
{
	int	ok;

	ok = SUCCESS;
	if (load_xpm_into_texture(ctxt->mlx, MENU_BG, &ctxt->menu.img_bg) == ERROR)
		ok = ERROR;
	if (load_xpm_into_texture(ctxt->mlx, MENU_TITLE, &ctxt->menu.img_title)
		== ERROR)
		ok = ERROR;
	if (load_xpm_into_texture(ctxt->mlx, MENU_ITEM_START,
			&ctxt->menu.img_item_start) == ERROR)
		ok = ERROR;
	if (load_xpm_into_texture(ctxt->mlx, MENU_ITEM_HELP,
			&ctxt->menu.img_item_help) == ERROR)
		ok = ERROR;
	if (load_xpm_into_texture(ctxt->mlx, MENU_ITEM_SET,
			&ctxt->menu.img_item_settings) == ERROR)
		ok = ERROR;
	if (load_xpm_into_texture(ctxt->mlx, MENU_ITEM_QUIT,
			&ctxt->menu.img_item_quit) == ERROR)
		ok = ERROR;
	if (load_xpm_into_texture(ctxt->mlx, MENU_SELECTOR,
			&ctxt->menu.img_selector) == ERROR)
		ok = ERROR;
	return (ok);
}

static int	items_images_ready(t_context *ctxt)
{
	return (ctxt->menu.img_item_start.img && ctxt->menu.img_item_help.img
		&& ctxt->menu.img_item_settings.img && ctxt->menu.img_item_quit.img
		&& ctxt->menu.img_selector.img);
}

int	init_menu(t_context *ctxt)
{
	ctxt->menu.open = 1;
	ctxt->menu.selected = 0;
	ctxt->menu.page = MENU_MAIN;
	ctxt->state = APP_MENU;
	ctxt->texture_pack = 0;
	load_menu_images(ctxt);
	return (SUCCESS);
}

void	open_menu(t_context *ctxt)
{
	ctxt->menu.open = 1;
	if (ctxt->state == APP_PLAYING)
		ctxt->state = APP_PAUSED;
}

void	close_menu(t_context *ctxt)
{
	ctxt->menu.open = 0;
	if (ctxt->state == APP_MENU)
		ctxt->state = APP_PLAYING;
	if (ctxt->state == APP_PAUSED)
		ctxt->state = APP_PLAYING;
}

void	reset_mouse_state(t_context *ctxt)
{
	if (ctxt->player)
	{
		ctxt->player->mouse_x = -1;
		ctxt->player->mouse_y = -1;
	}
}

void	toggle_menu(t_context *ctxt)
{
	if (ctxt->menu.open)
	{
		close_menu(ctxt);
		mlx_mouse_hide(ctxt->mlx->mlx, ctxt->mlx->mlx_win);
		reset_mouse_state(ctxt);
	}
	else
	{
		open_menu(ctxt);
		mlx_mouse_show(ctxt->mlx->mlx, ctxt->mlx->mlx_win);
	}
}

static void	draw_main_selector(t_context *ctxt, int sel, int x, int y)
{
	if (sel == 0)
		draw_menu_line(ctxt, x, y, 0x00FFFFFF, "> Start game");
	else
		draw_menu_line(ctxt, x, y, 0x00AAAAAA, "  Start game");
	if (sel == 1)
		draw_menu_line(ctxt, x, y + 24, 0x00FFFFFF, "> Controls/Help");
	else
		draw_menu_line(ctxt, x, y + 24, 0x00AAAAAA, "  Controls/Help");
	if (sel == 2)
		draw_menu_line(ctxt, x, y + 48, 0x00FFFFFF, "> Settings");
	else
		draw_menu_line(ctxt, x, y + 48, 0x00AAAAAA, "  Settings");
	if (sel == 3)
		draw_menu_line(ctxt, x, y + 72, 0x00FFFFFF, "> Quit");
	else
		draw_menu_line(ctxt, x, y + 72, 0x00AAAAAA, "  Quit");
}

static void	draw_main_selector_images(t_context *ctxt, int sel, int x_hint, int y_start)
{
	(void)x_hint;
	// Gather button sizes
	const int w0 = ctxt->menu.img_item_start.width;
	const int h0 = ctxt->menu.img_item_start.height;
	const int w1 = ctxt->menu.img_item_help.width;
	const int h1 = ctxt->menu.img_item_help.height;
	const int w2 = ctxt->menu.img_item_settings.width;
	const int h2 = ctxt->menu.img_item_settings.height;
	const int w3 = ctxt->menu.img_item_quit.width;
	const int h3 = ctxt->menu.img_item_quit.height;
	// Dynamic spacing between buttons
	const int gap = 24;
	// Compute max width and centered X
	int max_w = w0;
	if (w1 > max_w) max_w = w1;
	if (w2 > max_w) max_w = w2;
	if (w3 > max_w) max_w = w3;
	const int x = (WDW_WIDTH - max_w) / 2;
	// Compute Y positions for each button row
	int ys[4];
	int y = y_start;
	ys[0] = y;              y += h0 + gap;
	ys[1] = y;              y += h1 + gap;
	ys[2] = y;              y += h2 + gap;
	ys[3] = y;
	// Draw buttons
	draw_texture(ctxt, &ctxt->menu.img_item_start,    x, ys[0]);
	draw_texture(ctxt, &ctxt->menu.img_item_help,     x, ys[1]);
	draw_texture(ctxt, &ctxt->menu.img_item_settings, x, ys[2]);
	draw_texture(ctxt, &ctxt->menu.img_item_quit,     x, ys[3]);
	// Draw selector to the left, vertically centered on selected row
	const int sel_margin = 24;
	const int sel_x = x - ctxt->menu.img_selector.width - sel_margin;
	const int sel_y = ys[sel]
		+ ((sel == 0 ? h0 : sel == 1 ? h1 : sel == 2 ? h2 : h3)
			- ctxt->menu.img_selector.height) / 2;
	draw_texture(ctxt, &ctxt->menu.img_selector, sel_x, sel_y);
}

static void	draw_start_selector(t_context *ctxt, int sel, int x, int y)
{
	if (sel == 0)
		draw_menu_line(ctxt, x, y, 0x00FFFFFF, "> Texture pack 1");
	else
		draw_menu_line(ctxt, x, y, 0x00AAAAAA, "  Texture pack 1");
	if (sel == 1)
		draw_menu_line(ctxt, x, y + 24, 0x00FFFFFF, "> Texture pack 2");
	else
		draw_menu_line(ctxt, x, y + 24, 0x00AAAAAA, "  Texture pack 2");
	if (sel == 2)
		draw_menu_line(ctxt, x, y + 48, 0x00FFFFFF, "> Texture pack 3");
	else
		draw_menu_line(ctxt, x, y + 48, 0x00AAAAAA, "  Texture pack 3");
	if (sel == 3)
		draw_menu_line(ctxt, x, y + 72, 0x00FFFFFF, "> Back");
	else
		draw_menu_line(ctxt, x, y + 72, 0x00AAAAAA, "  Back");
}

static void	draw_help_page(t_context *ctxt, int x, int y)
{
	draw_menu_line(ctxt, x, y, 0x00FFCC00, "Controls");
	draw_menu_line(ctxt, x, y + 24, 0x00CCCCCC, "WASD: Move");
	draw_menu_line(ctxt, x, y + 48, 0x00CCCCCC, "Arrows: Look");
	draw_menu_line(ctxt, x, y + 72, 0x00CCCCCC, "M: Toggle menu overlay");
	draw_menu_line(ctxt, x, y + 120, 0x00FFFFFF, "> Back");
}

static void	draw_settings_page(t_context *ctxt, int x, int y)
{
	draw_menu_line(ctxt, x, y, 0x00FFCC00, "Settings");
	draw_menu_line(ctxt, x, y + 24, 0x00888888, "(placeholder)");
	draw_menu_line(ctxt, x, y + 72, 0x00FFFFFF, "> Back");
}

int	render_menu(t_context *ctxt)
{
	int	W;
	int	H;
	int	left;
	int	top_title;
	int	top_menu;

	W = WDW_WIDTH;
	H = WDW_HEIGHT;
	left = W / 10;
	top_title = H / 12;
	top_menu = H / 6;
	mlx_clear_window(ctxt->mlx->mlx, ctxt->mlx->mlx_win);
	if (ctxt->menu.img_bg.img)
		draw_texture(ctxt, &ctxt->menu.img_bg, 0, 0);
	int title_y = top_title;
	if (ctxt->menu.img_title.img)
	{
		int title_x = (W - ctxt->menu.img_title.width) / 2;
		draw_texture(ctxt, &ctxt->menu.img_title, title_x, title_y);
	}
	else
		draw_menu_line(ctxt, left, top_title, 0x00FFCC00, "Cub3D - Menu");
	int start_y = top_menu;
	if (ctxt->menu.img_title.img)
		start_y = title_y + ctxt->menu.img_title.height + 32;
	if (ctxt->menu.page == MENU_MAIN)
	{
		if (items_images_ready(ctxt))
			draw_main_selector_images(ctxt, ctxt->menu.selected, W / 2, start_y);
		else
			draw_main_selector(ctxt, ctxt->menu.selected, left, top_menu);
	}
	else if (ctxt->menu.page == MENU_START)
		draw_start_selector(ctxt, ctxt->menu.selected, left, top_menu);
	else if (ctxt->menu.page == MENU_HELP)
		draw_help_page(ctxt, left, top_menu);
	else if (ctxt->menu.page == MENU_SETTINGS)
		draw_settings_page(ctxt, left, top_menu);
	return (SUCCESS);
}

static void	move_selection_up(t_context *ctxt)
{
	int	max;

	max = 0;
	if (ctxt->menu.page == MENU_MAIN)
		max = 3;
	else if (ctxt->menu.page == MENU_START)
		max = 3;
	else if (ctxt->menu.page == MENU_HELP)
		max = 0;
	else if (ctxt->menu.page == MENU_SETTINGS)
		max = 0;
	if (ctxt->menu.selected > 0)
		ctxt->menu.selected = ctxt->menu.selected - 1;
	else
		ctxt->menu.selected = max;
}

static void	move_selection_down(t_context *ctxt)
{
	int	max;

	max = 0;
	if (ctxt->menu.page == MENU_MAIN)
		max = 3;
	else if (ctxt->menu.page == MENU_START)
		max = 3;
	else if (ctxt->menu.page == MENU_HELP)
		max = 0;
	else if (ctxt->menu.page == MENU_SETTINGS)
		max = 0;
	if (ctxt->menu.selected < max)
		ctxt->menu.selected = ctxt->menu.selected + 1;
	else
		ctxt->menu.selected = 0;
}

static void	set_menu_page(t_context *ctxt, t_menu_page page)
{
	ctxt->menu.page = page;
	ctxt->menu.selected = 0;
}

static int	select_main(t_context *ctxt)
{
	if (ctxt->menu.selected == 0)
	{
		set_menu_page(ctxt, MENU_START);
		return (SUCCESS);
	}
	if (ctxt->menu.selected == 1)
	{
		set_menu_page(ctxt, MENU_HELP);
		return (SUCCESS);
	}
	if (ctxt->menu.selected == 2)
	{
		set_menu_page(ctxt, MENU_SETTINGS);
		return (SUCCESS);
	}
	if (ctxt->menu.selected == 3)
		free_structs(ctxt);
	return (SUCCESS);
}

static int	select_start(t_context *ctxt)
{
	if (ctxt->menu.selected == 0)
	{
		ctxt->texture_pack = 0;
		return (attempt_start_game(ctxt));
	}
	if (ctxt->menu.selected == 1)
	{
		ctxt->texture_pack = 1;
		return (attempt_start_game(ctxt));
	}
	if (ctxt->menu.selected == 2)
	{
		ctxt->texture_pack = 2;
		return (attempt_start_game(ctxt));
	}
	if (ctxt->menu.selected == 3)
	{
		set_menu_page(ctxt, MENU_MAIN);
		return (SUCCESS);
	}
	return (SUCCESS);
}

static int	select_help_or_settings(t_context *ctxt)
{
	set_menu_page(ctxt, MENU_MAIN);
	return (SUCCESS);
}

static int	select_current(t_context *ctxt)
{
	if (ctxt->menu.page == MENU_MAIN)
		return (select_main(ctxt));
	if (ctxt->menu.page == MENU_START)
		return (select_start(ctxt));
	if (ctxt->menu.page == MENU_HELP)
		return (select_help_or_settings(ctxt));
	if (ctxt->menu.page == MENU_SETTINGS)
		return (select_help_or_settings(ctxt));
	return (SUCCESS);
}

int	attempt_start_game(t_context *ctxt)
{
	int	i;

	if (!ctxt->pending_map_path)
	{
		basic_error("No map file provided");
		return (ERROR);
	}
	if (validate_arguments(ctxt, ctxt->pending_map_path))
		return (ERROR);
	/* Load textures from XPM files */
	i = 0;
	while (i < 4)
	{
		if (load_xpm_into_texture(ctxt->mlx, ctxt->game->map_info.textures[i].path,
			&ctxt->game->map_info.textures[i]) == ERROR)
		{
			basic_error("Failed to load texture");
			return (ERROR);
		}
		i++;
	}
	/* create and initialize player */
	ctxt->player = c_alloc(1, sizeof(*(ctxt->player)));
	if (!ctxt->player)
	{
		basic_error("Memory allocation failed");
		return (ERROR);
	}
	ctxt->player->pos.x = ctxt->game->starting_position.x;
	ctxt->player->pos.y = ctxt->game->starting_position.y;
	ctxt->player->pos.z = 0.0f;
	if (ctxt->game->starting_direction == 'N')
	{
		ctxt->player->dir.x = 0.0f;
		ctxt->player->dir.y = -1.0f;
	}
	else if (ctxt->game->starting_direction == 'S')
	{
		ctxt->player->dir.x = 0.0f;
		ctxt->player->dir.y = 1.0f;
	}
	else if (ctxt->game->starting_direction == 'E')
	{
		ctxt->player->dir.x = 1.0f;
		ctxt->player->dir.y = 0.0f;
	}
	else if (ctxt->game->starting_direction == 'W')
	{
		ctxt->player->dir.x = -1.0f;
		ctxt->player->dir.y = 0.0f;
	}
	else
	{
		ctxt->player->dir.x = 1.0f;
		ctxt->player->dir.y = 0.0f;
	}
	ctxt->player->plane.x = -ctxt->player->dir.y * 0.66f;
	ctxt->player->plane.y = ctxt->player->dir.x * 0.66f;
	ctxt->player->move_speed = 0.05f;
	ctxt->player->rot_speed = 0.03f;
	ctxt->player->mouse_x = -1;
	ctxt->player->mouse_y = -1;
	ctxt->player->mouse_sensitivity = 0.001f;
	mlx_mouse_hide(ctxt->mlx->mlx, ctxt->mlx->mlx_win);
	close_menu(ctxt);
	return (SUCCESS);
}

/* Menu-specific key handling entry point used by key handler */
int	menu_handle_key(t_context *ctxt, int key)
{
	if (key == ARR_UP || key == UP)
		move_selection_up(ctxt);
	else if (key == ARR_DOWN || key == DOWN)
		move_selection_down(ctxt);
	else if (key == ENTER)
		return (select_current(ctxt));
	return (SUCCESS);
}
