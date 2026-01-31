/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   debug.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/24 15:36:09 by boschwie          #+#    #+#             */
/*   Updated: 2026/01/31 11:05:28 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <dirent.h>

#include "types.h"
#include "debug/debug.h"

/* Count and print number of open file descriptors for debugging */
void	print_fd_count(const char *tag)
{
	DIR				*d;
	struct dirent	*e;
	int				count;

	count = 0;
	d = opendir("/proc/self/fd");
	if (!d)
		return ;
	while ((e = readdir(d)))
	{
		if (e->d_name[0] != '.')
			count++;
	}
	closedir(d);
	printf("[FD DEBUG] %s -> open fd count: %d\n", tag, count);
}

/* Print retrieved map info (textures, filename and colors) */
void	print_map_info(t_game *game)
{
	const char	*names[4] = {"NO", "SO", "WE", "EA"};
	const char	*path;
	int			i;
	size_t		r;
	char		*row;

	if (!game)
		return ;
	printf("%s\n\n", PREF);
	printf(" Map file     : %s\n",
		game->map_info.filename ? game->map_info.filename : "(none)");
	printf(" ------------------------------------------------------------\n");
	for (i = 0; i < 4; ++i)
	{
		path = game->map_info.textures[i].path
			? game->map_info.textures[i].path : "(none)";
		printf(" Texture %-2s   : %s\n", names[i], path);
	}
	printf(" ------------------------------------------------------------\n");
	printf(" Floor color  : #%06X\n", (unsigned int)game->map_info.floor_color);
	printf(" Ceil  color  : #%06X\n",
		(unsigned int)game->map_info.ceiling_color);
	printf("\n");
	if (!game->map)
	{
		printf(" Map not loaded\n");
		return ;
	}
	printf(" Map (%d x %d):\n", game->height, game->width);
	r = 0;
	while (r < (size_t)game->height)
	{
		row = game->map[r];
		if (row)
			printf(" |%s|\n", row);
		else
			printf(" |%.*s|\n", game->width,
				"                                        ");
		r++;
	}
}
