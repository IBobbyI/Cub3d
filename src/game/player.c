/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/07 17:30:00 by rlarbi            #+#    #+#             */
/*   Updated: 2026/02/01 15:56:07 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "core/cub3d.h"
#include "config/constants.h"
#include "utils/utils.h"
#include "game/game.h"

/* Load all game textures from map info */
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
	else if (ctxt->game->starting_direction == 'W')
	{
		ctxt->player->dir.x = -1.0f;
		ctxt->player->dir.y = 0.0f;
	}
	else if (ctxt->game->starting_direction == 'E')
	{
		ctxt->player->dir.x = 1.0f;
		ctxt->player->dir.y = 0.0f;
	}
}

/* Initialize player position, direction, plane, speeds and mouse */
static void	init_player_params(t_context *ctxt)
{
	ctxt->player->pos.x = ctxt->game->starting_position.x;
	ctxt->player->pos.y = ctxt->game->starting_position.y;
	init_player_direction(ctxt);
	ctxt->player->plane.x = -ctxt->player->dir.y * 0.66f;
	ctxt->player->plane.y = ctxt->player->dir.x * 0.66f;
	ctxt->player->move_speed = 0.05f;
	ctxt->player->rot_speed = 0.03f;
	ctxt->player->mouse_x = -1;
	ctxt->player->mouse_y = -1;
	ctxt->player->mouse_sensitivity = 0.001f;
}

/* Initialize player and load all textures */
int	init_player_and_textures(t_context *ctxt)
{
	if (load_game_textures(ctxt) == ERROR)
		return (ERROR);
	if (load_anim_frames(ctxt) == ERROR)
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
	return (SUCCESS);
}
