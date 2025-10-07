/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/05 15:53:28 by boschwie          #+#    #+#             */
/*   Updated: 2025/10/05 15:53:28 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>

#include "cube.h"
#include "helpers.h"
#include "constants.h"

int	is_map_line(const char *s)
{
	size_t	i;
	char	c;
	int		has_map;

	i = 0;
	c = 0;
	has_map = 0;
	if (!s)
		return (0);
	while (s[i])
	{
		c = s[i];
		if (c == '0' || c == '1' || c == 'N' || c == 'S'
			|| c == 'E' || c == 'W')
			has_map = 1;
		else if (is_whitespace(c))
			;
		else
			return (0);
		i++;
	}
	return (has_map);
}

int	push_line(char ***arr, size_t *count, size_t *cap, const char *line)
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
		mem_set(tmp, 0, newcap * sizeof(char *));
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
	(*arr)[(*count)] = NULL;
	return (SUCCESS);
}
