/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/05 15:53:28 by boschwie          #+#    #+#             */
/*   Updated: 2025/10/05 15:53:28 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>

#include "constants.h"
#include "helpers.h"
#include "cube.h"

#include "debug.h"

/* Loads map from file, pads lines, and finds player start position */
int	get_map(char *filename, struct s_game *game)
{
	char	**lines;
	size_t	count;
	size_t	maxw;
	char	**map;
	size_t	r;

	lines = NULL;
	count = 0;
	maxw = 0;
	map = NULL;
	if (!filename || !game)
		return (ERROR);
	// print_fd_count("before collect_map_lines");
	lines = collect_map_lines(filename, &count, &maxw);
	// print_fd_count("after collect_map_lines");
	if (!lines || count == 0)
	{
		basic_error("No map found");
		strarray_delete_all(lines);
		return (ERROR);
	}
	map = pad_lines_to_map(lines, count, maxw);
	if (!map)
	{
		strarray_delete_all(lines);
		basic_error("Memory allocation failed");
		return (ERROR);
	}
	game->map = map;
	game->height = (int)count;
	game->width = (int)maxw;
	strarray_delete_all(lines);
	if (find_and_set_player(game) == ERROR)
	{
		r = 0;
		while (r < (size_t)game->height)
		{
			free(game->map[r]);
			r++;
		}
		free(game->map);
		game->map = NULL;
		return (ERROR);
	}
	if (validate_map_closed(game) == ERROR)
	{
		r = 0;
		while (r < (size_t)game->height)
		{
			free(game->map[r]);
			r++;
		}
		free(game->map);
		game->map = NULL;
		return (ERROR);
	}
	return (SUCCESS);
}
