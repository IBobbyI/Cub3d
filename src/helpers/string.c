/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   string.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 18:18:26 by boschwie          #+#    #+#             */
/*   Updated: 2025/10/05 16:13:28 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>

#include "cube.h"
#include "constants.h"
#include "helpers.h"

/* Returns the length of a string */
size_t	str_len(char *str)
{
	size_t	i;

	i = 0;
	if (!str || !str[0])
		return (SUCCESS);
	while (str[i])
		i++;
	return (i);
}

/* Compares 2 strings, returning any difference if found,
 * or an error in case at least on of the strings doesn't exist
*/
int	str_cmp(char *s1, char *s2)
{
	size_t	i;

	if (!s1 || !s2)
		return (-1);
	i = 0;
	while (s1[i] && s2[i] && s1[i] == s2[i])
		i++;
	return (s1[i] - s2[i]);
}

/* Function that allocates a new string that will take
 * the input string without any leading /trailing spaces in it
 */
char	*str_trim(char *str)
{
	char	*start;
	char	*end;
	char	*result;
	size_t	len;
	size_t	i;

	if (!str)
		return (NULL);
	start = str;
	while (*start && is_whitespace(*start))
		start++;
	end = start + str_len(start) - 1;
	while (end > start && is_whitespace(*end))
		end--;
	len = end - start + 1;
	result = malloc(len + 1);
	if (!result)
		return (NULL);
	i = -1;
	while (++i < len)
		result[i] = start[i];
	result[i] = '\0';
	return (result);
}

/* Duplicate using workspace helper */
char	*str_dup(const char *s)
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
