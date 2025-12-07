/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_rgb.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rlarbi <rlarbi@student.42nice.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/07 17:30:00 by rlarbi            #+#    #+#             */
/*   Updated: 2025/12/07 17:48:33 by rlarbi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include "constants.h"
#include "cube.h"
#include "helpers.h"

/* Validates that RGB components are non-empty and contain only digits */
static int	validate_rgb_parts(char **parts)
{
	int		i;
	char	*p;
	size_t	k;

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
	return (SUCCESS);
}

/* Parses RGB string (R,G,B) and converts to packed integer color */
int	parse_rgb_triplet(const char *s, int *out_color)
{
	char	**parts;
	int		rgb[3];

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
	if (validate_rgb_parts(parts) == ERROR)
		return (ERROR);
	rgb[0] = a_to_i(parts[0]);
	rgb[1] = a_to_i(parts[1]);
	rgb[2] = a_to_i(parts[2]);
	strarray_delete_all(parts);
	if (rgb[0] < 0 || rgb[0] > 255 || rgb[1] < 0
		|| rgb[1] > 255 || rgb[2] < 0 || rgb[2] > 255)
	{
		basic_error("RGB: Component out of range (0-255)");
		return (ERROR);
	}
	*out_color = (rgb[0] << 16) | (rgb[1] << 8) | rgb[2];
	return (SUCCESS);
}
