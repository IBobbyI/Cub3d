/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_init.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rlarbi <rlarbi@student.42nice.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/07 17:30:00 by rlarbi            #+#    #+#             */
/*   Updated: 2026/01/04 17:20:23 by rlarbi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cube.h"
#include "constants.h"
#include "helpers.h"

/* Set player initial direction vector based on map starting char */
static void	init_player_direction(t_context *ctxt)
{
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
}

/* Load all 4 wall textures (NO, SO, WE, EA) from XPM files */
static int	load_game_textures(t_context *ctxt)
{
	int	i;

	i = 0;
	while (i < 4)
	{
		if (load_xpm_into_texture(ctxt->mlx,
				ctxt->game->map_info.textures[i].path,
				&ctxt->game->map_info.textures[i]) == ERROR)
		{
			basic_error("Failed to load texture");
			return (ERROR);
		}
		i++;
	}
	if (ctxt->game->map_info.door_texture.path)
	{
		if (load_xpm_into_texture(ctxt->mlx,
				ctxt->game->map_info.door_texture.path,
				&ctxt->game->map_info.door_texture) == ERROR)
		{
			basic_error("Failed to load door texture");
			return (ERROR);
		}
	}
	else
	{
		ctxt->game->map_info.door_texture.addr = NULL;
		ctxt->game->map_info.door_texture.img = NULL;
	}
	return (SUCCESS);
}

/* Initialize player position, direction, plane, speeds and mouse */
static void	init_player_params(t_context *ctxt)
{
	ctxt->player->pos.x = ctxt->game->starting_position.x;
	ctxt->player->pos.y = ctxt->game->starting_position.y;
	ctxt->player->pos.z = 0.0f;
	init_player_direction(ctxt);
	ctxt->player->plane.x = -ctxt->player->dir.y * 0.66f;
	ctxt->player->plane.y = ctxt->player->dir.x * 0.66f;
	ctxt->player->move_speed = 0.05f;
	ctxt->player->rot_speed = 0.03f;
	ctxt->player->mouse_x = -1;
	ctxt->player->mouse_y = -1;
	ctxt->player->mouse_sensitivity = 0.001f;
}

/* Validate map, load textures, init player and start game */
int	attempt_start_game(t_context *ctxt)
{
	if (!ctxt->pending_map_path)
	{
		basic_error("No map file provided");
		return (ERROR);
	}
	if (validate_arguments(ctxt, ctxt->pending_map_path))
		return (ERROR);
	if (load_game_textures(ctxt) == ERROR)
		return (ERROR);
	ctxt->player = c_alloc(1, sizeof(*(ctxt->player)));
	if (!ctxt->player)
	{
		basic_error("Memory allocation failed");
		return (ERROR);
	}
	init_player_params(ctxt);
	init_doors(ctxt->game);
	if (ctxt->mlx && ctxt->mlx->mlx && ctxt->mlx->mlx_win)
		mlx_mouse_hide(ctxt->mlx->mlx, ctxt->mlx->mlx_win);
	close_menu(ctxt);
	return (SUCCESS);
}
