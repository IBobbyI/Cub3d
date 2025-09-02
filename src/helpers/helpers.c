/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helpers.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 18:18:26 by boschwie          #+#    #+#             */
/*   Updated: 2025/09/02 10:01:09 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cube.h"

/* Returns the length of a string */
size_t	str_len(char *str)
{
	size_t	i;

	i = 0;
	if (!str || !str[0])
		return (0);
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

/* Takes a character as argument and checks if it is a whitespace or not */
int	is_whitespace(char c)
{
	return (c == ' ' || c == '\t' || c == '\n' || c == '\r');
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

/* Function that returns the number of strings in a string array */
size_t	strarray_size(char **array)
{
	size_t	i;

	i = 0;
	while (array[i])
		i++;
	return (i);
}

/* Free function that frees a string array fully and frees
 * the initial pointer as well*/
void	strarray_delete_all(char **array)
{
	size_t	i;

	i = 0;
	while (array[i])
	{
		free(array[i]);
		i++;
	}
	free(array);
}
