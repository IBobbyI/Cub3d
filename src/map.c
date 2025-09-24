/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/24 12:22:32 by boschwie          #+#    #+#             */
/*   Updated: 2025/09/24 15:56:48 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <fcntl.h>
#include <stdlib.h>

#include "constants.h"
#include "cube.h"
#include "helpers.h"

/* No globals: fill provided t_map_info */
static int	texture_index(char *key)
{
	if (!key)
		return (-1);
	if (str_cmp(key, "NO") == 0)
		return (0);
	if (str_cmp(key, "SO") == 0)
		return (1);
	if (str_cmp(key, "WE") == 0)
		return (2);
	if (str_cmp(key, "EA") == 0)
		return (3);
	return (-1);
}

/* Duplicate using workspace helper str_len and manual copy (no strlen/memcpy) */
static char	*str_dup(const char *s)
{
	size_t	i;
	size_t	len;
	char	*dup;

	if (!s)
		return (NULL);
	len = str_len((char *)s);
	dup = malloc(len + 1);
	if (!dup)
		return (NULL);
	i = 0;
	while (i < len)
	{
		dup[i] = s[i];
		i++;
	}
	dup[i] = '\0';
	return (dup);
}

/* Append single char into growing buffer (caller maintains len/cap) */
static int	append_char(char **buf, size_t *len, size_t *cap, char c)
{
	char	*new;
	size_t	i;
	size_t	new_cap;

	if (*len + 1 >= *cap)
	{
		if (*cap == 0)
			new_cap = 128;
		else
			new_cap = (*cap * 2);
		new = malloc(new_cap);
		if (!new)
			return (ERROR);
		i = -1;
		while (++i < *len)
			new[i] = (*buf)[i];
		if (*buf)
			free(*buf);
		*buf = new;
		*cap = new_cap;
	}
	(*buf)[(*len)++] = c;
	return (SUCCESS);
}

/* Process one logical line (no trailing newline) */
static int	process_line(char *line, struct s_map_info *map_info, int *found)
{
	char	*trimmed;
	char	**parts;
	int		idx;

	trimmed = str_trim(line);
	if (!trimmed)
		return (SUCCESS);
	if (trimmed[0] == '\0')
	{
		free(trimmed);
		return (SUCCESS);
	}
	parts = split(trimmed, ' ');
	free(trimmed);
	if (!parts)
		return (SUCCESS);
	idx = texture_index(parts[0]);
	if (idx >= 0)
	{
		if (!parts[1] || str_len(parts[1]) == 0)
		{
			strarray_delete_all(parts);
			basic_error("Missing texture path");
			return (ERROR);
		}
		if (map_info->texures[idx].path)
			free(map_info->texures[idx].path);
		map_info->texures[idx].path = str_dup(parts[1]);
		(*found)++;
	}
	strarray_delete_all(parts);
	return (SUCCESS);
}

/* Parse the file, extract the 4 texture paths (NO, SO, WE, EA).
 * Fill the provided map_info structure. Uses open/read/close only.
 */
int	get_textures(char *filename, struct s_map_info *map_info)
{
	int		fd;
	ssize_t	nr;
	char	buffer[1024];
	char	*line;
	size_t	line_len;
	size_t	line_cap;
	int		found;
	size_t	i;
	int		rc;
	char	c;

	if (!filename || !map_info)
		return (ERROR);
	mem_set(map_info, 0, sizeof(*map_info));
	fd = open(filename, O_RDONLY);
	if (fd < 0)
	{
		basic_error("Open failed");
		free_map_info(map_info);
		return (ERROR);
	}
	line = NULL;
	line_len = 0;
	line_cap = 0;
	found = 0;
	while ((nr = read(fd, buffer, sizeof(buffer))) > 0)
	{
		i = 0;
		while (i < (size_t)nr)
		{
			c = buffer[i++];
			if (c == '\n')
			{
				if (append_char(&line, &line_len, &line_cap, '\0') == ERROR)
				{
					free(line);
					close(fd);
					free_map_info(map_info);
					return (ERROR);
				}
				line_len--;
				rc = process_line(line, map_info, &found);
				if (rc == ERROR)
				{
					free(line);
					close(fd);
					free_map_info(map_info);
					return (ERROR);
				}
				line_len = 0;
			}
			else
			{
				if (append_char(&line, &line_len, &line_cap, c) == ERROR)
				{
					free(line);
					close(fd);
					free_map_info(map_info);
					return (ERROR);
				}
			}
			if (found >= 4)
				break ;
		}
		if (found >= 4)
			break ;
	}
	if (line && line_len > 0 && found < 4)
	{
		if (append_char(&line, &line_len, &line_cap, '\0') == ERROR)
		{
			free(line);
			close(fd);
			free_map_info(map_info);
			return (ERROR);
		}
		rc = process_line(line, map_info, &found);
		if (rc == ERROR)
		{
			free(line);
			close(fd);
			free_map_info(map_info);
			return (ERROR);
		}
	}
	if (line)
		free(line);
	close(fd);
	if (found < 4)
	{
		basic_error("Not all textures defined (NO, SO, WE, EA required)");
		free_map_info(map_info);
		close(fd);
		return (ERROR);
	}
	if (map_info->filename)
		free(map_info->filename);
	map_info->filename = str_dup(filename);
	close(fd);
	return (SUCCESS);
}
