/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/24 12:22:32 by boschwie          #+#    #+#             */
/*   Updated: 2025/10/07 14:43:43 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <fcntl.h>
#include <stdlib.h>

#include "constants.h"
#include "cube.h"
#include "helpers.h"

#include "debug.h"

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

static int	set_texture(struct s_map_info *map_info, char **parts, int *found)
{
	int	idx;

	idx = texture_index(parts[0]);
	if (idx >= 0)
	{
		if (!parts[1] || str_len(parts[1]) == 0)
		{
			basic_error("Missing texture path");
			return (ERROR);
		}
		if (map_info->texures[idx].path)
			free(map_info->texures[idx].path);
		map_info->texures[idx].path = str_dup(parts[1]);
		(*found)++;
	}
	return (SUCCESS);
}

/* Process one logical line (no trailing newline) */
static int	process_line(char *line, struct s_map_info *map_info, int *found)
{
	char	*trimmed;
	char	**parts;
	int		rc;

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
	rc = set_texture(map_info, parts, found);
	strarray_delete_all(parts);
	return (rc);
}

static int	init_map_info(struct s_map_info *map_info)
{
	mem_set(map_info, 0, sizeof(*map_info));
	return (SUCCESS);
}

static int	open_file(char *filename, int *fd)
{
	*fd = open(filename, O_RDONLY);
	if (*fd < 0)
	{
		basic_error("Open failed");
		return (ERROR);
	}
	return (SUCCESS);
}

static int	process_file(int fd, struct s_map_info *map_info, int *found)
{
	char	*line;
	size_t	line_len;
	size_t	line_cap;
	int		rc;

	line = NULL;
	line_len = 0;
	line_cap = 0;
	*found = 0;
	while (1)
	{
		rc = read_line(fd, &line, &line_len, &line_cap);
		if (rc == -1)
		{
			free(line);
			return (ERROR);
		}
		if (rc == 0)
			break ;
		rc = process_line(line, map_info, found);
		if (rc == ERROR)
		{
			free(line);
			return (ERROR);
		}
		line_len = 0;
		if (*found >= 4)
			break ;
	}
	if (line)
		free(line);
	return (SUCCESS);
}

/* Parse the file, extract the 4 texture paths (NO, SO, WE, EA).
 * Fill the provided map_info structure.
 */
int	get_textures(char *filename, struct s_map_info *map_info)
{
	int	fd;
	int	found;
	int	rc;

	if (!filename || !map_info)
		return (ERROR);
	rc = init_map_info(map_info);
	if (rc == ERROR)
		return (ERROR);
	rc = open_file(filename, &fd);
	if (rc == ERROR)
	{
		free_map_info(map_info);
		return (ERROR);
	}
	rc = process_file(fd, map_info, &found);
	close(fd);
	if (rc == ERROR)
	{
		free_map_info(map_info);
		return (ERROR);
	}
	if (found < 4)
	{
		printf("Found = [%d]\n", found);
		basic_error("Not all textures defined (NO, SO, WE, EA required)");
		free_map_info(map_info);
		return (ERROR);
	}
	if (map_info->filename)
		free(map_info->filename);
	map_info->filename = str_dup(filename);
	return (SUCCESS);
}
