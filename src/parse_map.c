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
#include <stdio.h>

#include "constants.h"
#include "helpers.h"
#include "cube.h"

/* Return 1 if line contains only map chars (0/1/N/S/E/W) and spaces and at least one map char */
static int is_map_line(const char *s)
{
	size_t i;
	char c;
	int has_map;

	has_map = 0;
	if (!s)
		return (0);
	i = 0;
	while (s[i])
	{
		c = s[i++];
		if (c == '0' || c == '1' || c == 'N' || c == 'S' || c == 'E' || c == 'W')
			has_map = 1;
		else if (is_whitespace(c))
			;
		else
			return (0);
	}
	return (has_map);
}

/* push_line: append a strdup'd line into array, growing it as needed */
static int	push_line(char ***arr, size_t *count, size_t *cap, const char *line)
{
	char	**tmp;
	size_t	i;
	size_t	newcap;

	i = 0;
	newcap = 0;
	if (*count + 1 >= *cap)
	{
		if (*cap == 0)
			newcap = 16;
		else
			newcap = (*cap * 2);
		tmp = malloc(newcap * sizeof(char *));
		if (!tmp)
			return (ERROR);
		while (i < *count)
		{
			tmp[i] = (*arr)[i];
			i++;
		}
		if (*arr)
			free(*arr);
		*arr = tmp;
		*cap = newcap;
	}
	(*arr)[(*count)] = str_dup(line);
	if (!(*arr)[(*count)])
		return (ERROR);
	(*count)++;
	return (SUCCESS);
}

/* collect_map_lines: read file, collect contiguous map lines, return malloc'd array */
static char	**collect_map_lines(const char *filename, size_t *out_count, size_t *out_maxw)
{
	int		fd;
	ssize_t	nr;
	char	buf[1024];
	char	*line;
	size_t	len;
	size_t	cap;
	size_t	i;
	char	c;
	char	**lines;
	size_t	count;
	size_t	caparr;
	int		in_map;
	size_t	maxw;

	line = NULL;
	len = 0;
	cap = 0;
	i = 0;
	c = 0;
	lines = NULL;
	count = 0;
	caparr = 0;
	in_map = 0;
	maxw = 0;
	fd = open(filename, O_RDONLY);
	if (fd < 0)
	{
		basic_error("open failed");
		return (NULL);
	}
	nr = read(fd, buf, sizeof(buf));
	while (nr > 0)
	{
		i = 0;
		while (i < (size_t)nr)
		{
			c = buf[i];
			i++;
			if (c == '\n')
			{
				if (append_char(&line, &len, &cap, '\0') == ERROR)
				{
					free(line);
					close(fd);
					strarray_delete_all(lines);
					return (NULL);
				}
				len--;
				if (is_map_line(line))
				{
					in_map = 1;
					if (push_line(&lines, &count, &caparr, line) == ERROR)
					{
						free(line);
						close(fd);
						strarray_delete_all(lines);
						return (NULL);
					}
					if (str_len(line) > maxw)
						maxw = str_len(line);
				}
				else if (in_map && line[0] != '\0')
					in_map = 0;
				free(line);
				line = NULL;
				len = 0;
				cap = 0;
			}
			else
			{
				if (append_char(&line, &len, &cap, c) == ERROR)
				{
					free(line);
					close(fd);
					strarray_delete_all(lines);
					return (NULL);
				}
			}
		}
		nr = read(fd, buf, sizeof(buf));
	}
	if (line && len > 0)
	{
		if (append_char(&line, &len, &cap, '\0') == ERROR)
		{
			free(line);
			close(fd);
			strarray_delete_all(lines);
			return (NULL);
		}
		if (is_map_line(line))
		{
			if (push_line(&lines, &count, &caparr, line) == ERROR)
			{
				free(line);
				close(fd);
				strarray_delete_all(lines);
				return (NULL);
			}
			if (str_len(line) > maxw)
				maxw = str_len(line);
		}
		free(line);
	}
	close(fd);
	*out_count = count;
	*out_maxw = maxw;
	return (lines);
}

/* pad_lines_to_map: convert collected lines into a rectangular null-terminated char** */
static char	**pad_lines_to_map(char **lines, size_t count, size_t maxw)
{
	size_t	r;
	size_t	k;
	size_t	len;
	char	**map;

	r = 0;
	map = malloc((count + 1) * sizeof(char *));
	if (!map)
		return (NULL);
	while (r < count)
	{
		len = str_len(lines[r]);
		map[r] = malloc(maxw + 1);
		if (!map[r])
		{
			while (r > 0)
			{
				r--;
				free(map[r]);
			}
			free(map);
			return (NULL);
		}
		k = 0;
		while (k < maxw)
		{
			if (k < len)
				map[r][k] = lines[r][k];
			else
				map[r][k] = ' ';
			k++;
		}
		map[r][maxw] = '\0';
		r++;
	}
	map[count] = NULL;
	return (map);
}

/* find_and_set_player: locate single start char, set game fields and replace with '0' */
static int	find_and_set_player(struct s_game *game)
{
	size_t	r;
	size_t	c;
	int		player_count;
	char	ch;

	r = 0;
	c = 0;
	player_count = 0;
	while (r < (size_t)game->height)
	{
		c = 0;
		while (c < (size_t)game->width)
		{
			ch = game->map[r][c];
			if (ch == 'N' || ch == 'S' || ch == 'E' || ch == 'W')
			{
				player_count++;
				game->starting_position.x = (float)c + 0.5f;
				game->starting_position.y = (float)r + 0.5f;
				game->starting_direction = ch;
				game->map[r][c] = '0';
			}
			c++;
		}
		r++;
	}
	if (player_count == 0)
		basic_error("No player start found");
	if (player_count > 1)
		basic_error("Multiple player starts found");
	if (player_count == 1)
		return (SUCCESS);
	return (ERROR);
}

/* Public: orchestrate map loading using the small helpers above */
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
	lines = collect_map_lines(filename, &count, &maxw);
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
	return (SUCCESS);
}
