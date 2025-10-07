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

#include "cube.h"
#include "constants.h"
#include "helpers.h"

static void	draw_menu_line(t_context *ctxt, int x, int y, int color, char *text)
{
	mlx_string_put(ctxt->mlx->mlx, ctxt->mlx->mlx_win, x, y, color, text);
}

int	init_menu(t_context *ctxt)
{
	ctxt->menu.open = 1;
	ctxt->menu.selected = 0;
	ctxt->menu.page = MENU_MAIN;
	ctxt->state = APP_MENU;
	ctxt->texture_pack = 0;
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

void	toggle_menu(t_context *ctxt)
{
	if (ctxt->menu.open)
		close_menu(ctxt);
	else
		open_menu(ctxt);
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
	mlx_clear_window(ctxt->mlx->mlx, ctxt->mlx->mlx_win);
	draw_menu_line(ctxt, 40, 40, 0x00FFCC00, "Cub3D - Menu");
	if (ctxt->menu.page == MENU_MAIN)
		draw_main_selector(ctxt, ctxt->menu.selected, 40, 100);
	else if (ctxt->menu.page == MENU_START)
		draw_start_selector(ctxt, ctxt->menu.selected, 40, 100);
	else if (ctxt->menu.page == MENU_HELP)
		draw_help_page(ctxt, 40, 100);
	else if (ctxt->menu.page == MENU_SETTINGS)
		draw_settings_page(ctxt, 40, 100);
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
/*
 * For later usage, if we want to further customize the
 * game experience with different texture packs
 */
// static void	apply_texture_pack_paths(t_context *ctxt)
// {
// 	const char	*no;
// 	const char	*so;
// 	const char	*we;
// 	const char	*ea;
// 	int			i;

// 	no = NULL;
// 	so = NULL;
// 	we = NULL;
// 	ea = NULL;
// 	if (ctxt->texture_pack == 0)
// 	{
// 		no = "assets/pack1/no.xpm";
// 		so = "assets/pack1/so.xpm";
// 		we = "assets/pack1/we.xpm";
// 		ea = "assets/pack1/ea.xpm";
// 	}
// 	else if (ctxt->texture_pack == 1)
// 	{
// 		no = "assets/pack2/no.xpm";
// 		so = "assets/pack2/so.xpm";
// 		we = "assets/pack2/we.xpm";
// 		ea = "assets/pack2/ea.xpm";
// 	}
// 	else if (ctxt->texture_pack == 2)
// 	{
// 		no = "assets/pack3/no.xpm";
// 		so = "assets/pack3/so.xpm";
// 		we = "assets/pack3/we.xpm";
// 		ea = "assets/pack3/ea.xpm";
// 	}
// 	i = 0;
// 	while (i < 4)
// 	{
// 		if (ctxt->game->map_info.texures[i].path)
// 		{
// 			free(ctxt->game->map_info.texures[i].path);
// 			ctxt->game->map_info.texures[i].path = NULL;
// 		}
// 		i++;
// 	}
// 	ctxt->game->map_info.texures[0].path = str_dup((char *)no);
// 	ctxt->game->map_info.texures[1].path = str_dup((char *)so);
// 	ctxt->game->map_info.texures[2].path = str_dup((char *)we);
// 	ctxt->game->map_info.texures[3].path = str_dup((char *)ea);
// }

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
	if (!ctxt->pending_map_path)
	{
		basic_error("No map file provided");
		return (ERROR);
	}
	if (validate_arguments(ctxt, ctxt->pending_map_path))
		return (ERROR);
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
