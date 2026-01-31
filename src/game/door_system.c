/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   door_system.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/04 00:00:00 by rlarbi            #+#    #+#             */
/*   Updated: 2026/01/31 10:57:12 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "core/cub3d.h"
#include <math.h>
#include <stdlib.h>

/* Initialize door open state tracking */
void	init_doors(t_game *game)
{
	int	i;
	int	j;
	int	len;

	if (!game || !game->map)
		return ;
	game->door_open_state = malloc(sizeof(char *) * (game->height + 1));
	if (!game->door_open_state)
		return ;
	i = 0;
	while (i < game->height)
	{
		len = 0;
		while (game->map[i] && game->map[i][len])
			len++;
		game->door_open_state[i] = malloc(sizeof(char) * (len + 1));
		if (!game->door_open_state[i])
		{
			while (--i >= 0)
				free(game->door_open_state[i]);
			free(game->door_open_state);
			game->door_open_state = NULL;
			return ;
		}
		j = 0;
		while (j < len)
		{
			game->door_open_state[i][j] = '0';
			j++;
		}
		game->door_open_state[i][j] = '\0';
		i++;
	}
	game->door_open_state[i] = NULL;
}

/**
 * Useless on Linux i think, works only when ran on Mac
 */
/* Play door open sound in background */
static void	play_door_sound(void)
{
	system("paplay assets/sounds/open1.wav 2>/dev/null &");
}

/* Check if player is close to door position */
static int	is_player_near_door(t_context *ctxt, int door_x, int door_y)
{
	double	dx;
	double	dy;
	double	distance;

	dx = ctxt->player->pos.x - (door_x + 0.5);
	dy = ctxt->player->pos.y - (door_y + 0.5);
	distance = sqrt(dx * dx + dy * dy);
	return (distance < 1.5);
}

/* Check if door should be open (player nearby) */
// int	is_door_open(t_game *game, int x, int y)
// {
// 	(void)game;
// 	(void)x;
// 	(void)y;
// 	return (0);
// }

/*CAREFUL : FUNCTION USELESS, WILL HAVE TO ADAPT LATER */
/* Toggle door - not used in simple system */
void	toggle_door(t_context *ctxt)
{
	(void)ctxt;
}

/* Check if door at position should block raycasting */
int	should_door_block(t_context *ctxt, int x, int y)
{
	int	is_near;

	if (!ctxt || !ctxt->game || !ctxt->game->map)
		return (0);
	if (y < 0 || y >= ctxt->game->height || x < 0)
		return (0);
	if (!ctxt->game->map[y] || ctxt->game->map[y][x] != 'D')
		return (0);
	is_near = is_player_near_door(ctxt, x, y);
	if (ctxt->game->door_open_state && ctxt->game->door_open_state[y]
		&& ctxt->game->door_open_state[y][x] == '0' && is_near)
	{
		ctxt->game->door_open_state[y][x] = '1';
		play_door_sound();
	}
	else if (ctxt->game->door_open_state && ctxt->game->door_open_state[y]
		&& ctxt->game->door_open_state[y][x] == '1' && !is_near)
	{
		ctxt->game->door_open_state[y][x] = '0';
	}
	return (!is_near);
}
