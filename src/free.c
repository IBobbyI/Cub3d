/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 16:08:44 by boschwie          #+#    #+#             */
/*   Updated: 2026/01/26 09:29:22 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>

#include "cube.h"
#include "types.h"
#include "constants.h"

/* Free 2D map array by freeing each row then the array itself */
void	free_map_grid(char **map, int height)
{
	int	r;

	if (!map)
		return ;
	r = 0;
	while (r < height)
	{
		free(map[r]);
		r++;
	}
	free(map);
}

/* Free MLX resources: image, window, display and MLX pointer */
void	free_mlx(t_context *ctxt)
{
	if (ctxt->mlx->img)
		mlx_destroy_image(ctxt->mlx->mlx, ctxt->mlx->img);
	if (ctxt->mlx->mlx_win)
		mlx_destroy_window(ctxt->mlx->mlx, ctxt->mlx->mlx_win);
	if (ctxt->mlx->mlx)
	{
		mlx_destroy_display(ctxt->mlx->mlx);
		free(ctxt->mlx->mlx);
	}
}

/* Free any strings in a s_map_info */
void	free_map_info(t_map_info *mi)
{
	int	i;

	if (!mi)
		return ;
	if (mi->filename)
	{
		free(mi->filename);
		mi->filename = NULL;
	}
	if (mi->door_texture.path)
	{
		free(mi->door_texture.path);
		mi->door_texture.path = NULL;
	}
	i = 0;
	while (i < 4)
	{
		if (mi->textures[i].path)
		{
			free(mi->textures[i].path);
			mi->textures[i].path = NULL;
		}
		i++;
	}
	mi->floor_color = 0;
	mi->ceiling_color = 0;
}

/* Free any data in mlx_structure */
int	free_structs(t_context *ctxt)
{
	if (ctxt && ctxt->mlx)
	{
		destroy_texture(ctxt->mlx, &ctxt->menu.img_bg);
		destroy_texture(ctxt->mlx, &ctxt->menu.img_title);
		destroy_texture(ctxt->mlx, &ctxt->menu.img_item_start);
		destroy_texture(ctxt->mlx, &ctxt->menu.img_item_help);
		destroy_texture(ctxt->mlx, &ctxt->menu.img_item_settings);
		destroy_texture(ctxt->mlx, &ctxt->menu.img_item_quit);
		destroy_texture(ctxt->mlx, &ctxt->menu.img_selector);
		if (ctxt->game)
		{
			int i = 0;
			while (i < 4)
			{
				destroy_texture(ctxt->mlx, &ctxt->game->map_info.textures[i]);
				i++;
			}
			destroy_texture(ctxt->mlx, &ctxt->game->map_info.door_texture);
		}
		free_mlx(ctxt);
		free(ctxt->mlx);
		ctxt->mlx = NULL;
	}

	if (ctxt && ctxt->game)
	{
		free_map_grid(ctxt->game->map, ctxt->game->height);
		if (ctxt->game->door_open_state)
			free_map_grid(ctxt->game->door_open_state, ctxt->game->height);
		free_map_info(&ctxt->game->map_info);
		free(ctxt->game);
		ctxt->game = NULL;
	}
	if (ctxt && ctxt->player)
		free(ctxt->player);
	free(ctxt);
	ctxt = NULL;
	return (SUCCESS);
}
