/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/24 12:22:32 by boschwie          #+#    #+#             */
/*   Updated: 2025/11/20 15:45:40 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <fcntl.h>
#include <stdlib.h>

#include "constants.h"
#include "cube.h"
#include "helpers.h"

static int	parse_rgb_triplet(const char *s, int *out_color)
{
	char	**parts;
	int		r;
	int		g;
	int		b;
	int		i;
	char	*p;
	size_t	k;

	if (!s || !out_color)
		return (ERROR);
	parts = split(s, ',');
	if (!parts)
		return (ERROR);
	if (strarray_size(parts) != 3)
	{
		strarray_delete_all(parts);
		basic_error("RGB: Wrong component count");
		return (ERROR);
	}
	i = 0;
	while (i < 3)
	{
		p = parts[i];
		k = 0;
		if (!p || p[0] == '\0')
		{
			strarray_delete_all(parts);
			basic_error("RGB: Empty component");
			return (ERROR);
		}
		while (p[k])
		{
			if (!is_digit((int)p[k]))
			{
				strarray_delete_all(parts);
				basic_error("RGB: Non digit");
				return (ERROR);
			}
			k++;
		}
		i++;
	}
	r = a_to_i(parts[0]);
	g = a_to_i(parts[1]);
	b = a_to_i(parts[2]);
	strarray_delete_all(parts);
	if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255)
	{
		basic_error("RGB: Component out of range (0-255)");
		return (ERROR);
	}
	*out_color = (r << 16) | (g << 8) | b;
	return (SUCCESS);
}

static int	set_color(struct s_map_info *map_info, char **parts,
	int *found_colors)
{
	int	tmp;

	if (str_cmp(parts[0], "F") == 0)
	{
		if (!parts[1] || parse_rgb_triplet(parts[1], &tmp) == ERROR)
			return (ERROR);
		map_info->floor_color = tmp;
		(*found_colors)++;
	}
	else if (str_cmp(parts[0], "C") == 0)
	{
		if (!parts[1] || parse_rgb_triplet(parts[1], &tmp) == ERROR)
			return (ERROR);
		map_info->ceiling_color = tmp;
		(*found_colors)++;
	}
	return (SUCCESS);
}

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
		if (map_info->textures[idx].path)
			free(map_info->textures[idx].path);
		map_info->textures[idx].path = str_dup(parts[1]);
		(*found)++;
	}
	return (SUCCESS);
}

static int	process_line(char *line, struct s_map_info *map_info,
		int *found_textures, int *found_colors)
{
	char	*trimmed;
	char	**parts;
	int		rc;

	trimmed = str_trim(line, "\n\r\t ");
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
	rc = set_texture(map_info, parts, found_textures);
	if (rc == SUCCESS)
		rc = set_color(map_info, parts, found_colors);
	strarray_delete_all(parts);
	return (rc);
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

static int	process_file(int fd, struct s_map_info *map_info,
		int *found_textures, int *found_colors)
{
	char	*line;
	int		rc;

	*found_textures = 0;
	*found_colors = 0;
	while ((line = get_next_line(fd)) != NULL)
	{
		rc = process_line(line, map_info, found_textures, found_colors);
		free(line);
		if (rc == ERROR)
			return (ERROR);
		if (*found_textures >= 4 && *found_colors >= 2)
			return (SUCCESS);
	}
	return (SUCCESS);
}

/* Parse the file, extract the 4 texture paths (NO, SO, WE, EA).
 * Fill the provided map_info structure.
 */
int	get_textures(char *filename, struct s_map_info *map_info)
{
	int	fd;
	int	found_textures;
	int	found_colors;
	int	rc;

	if (!filename || !map_info)
		return (ERROR);
	rc = open_file(filename, &fd);
	if (rc == ERROR)
	{
		free_map_info(map_info);
		return (ERROR);
	}
	rc = process_file(fd, map_info, &found_textures, &found_colors);
	close(fd);
	if (rc == ERROR)
	{
		free_map_info(map_info);
		return (ERROR);
	}
	if (found_textures < 4)
	{
		basic_error("Not all textures defined (NO, SO, WE, EA required)");
		free_map_info(map_info);
		return (ERROR);
	}
	if (found_colors < 2)
	{
		basic_error("Floor and ceiling colors (F, C) missing");
		free_map_info(map_info);
		return (ERROR);
	}
	if (map_info->filename)
		free(map_info->filename);
	map_info->filename = str_dup(filename);
	return (SUCCESS);
}
