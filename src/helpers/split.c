/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   split.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/02 09:47:07 by boschwie          #+#    #+#             */
/*   Updated: 2025/09/24 13:56:04 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>

#include "helpers.h"
#include "cube.h"

/* Duplicates a string up to n chars */
static char	*ft_strndup(char *s, size_t n)
{
	size_t	i;
	char	*new;

	i = 0;
	if (n == 0)
		return (NULL);
	new = malloc(sizeof(char) * (n + 1));
	if (new == 0)
		return (NULL);
	while (i < n)
	{
		new[i] = s[i];
		i++;
	}
	new[i] = '\0';
	return (new);
}

/* Counts the number of tokens that need to be splitted*/
static size_t	ft_count_words(char *s, char c)
{
	size_t	count;
	size_t	i;

	i = 0;
	count = 0;
	while (s[i] != '\0')
	{
		if ((i == 0 && s[i] != c)
			|| (s[i] == c && s[i + 1] != '\0' && s[i + 1] != c))
			count++;
		i++;
	}
	return (count);
}

/* Splits a string according to a given char, and stores the result as tokens
 * in a null-terminated string array */
char	**split(char *s, char c)
{
	char	**tab;
	size_t	i;
	size_t	k;
	size_t	save;

	i = 0;
	k = 0;
	tab = malloc(sizeof(char *) * (ft_count_words(s, c) + 1));
	if (!tab)
		return (NULL);
	while (i < ft_count_words(s, c) && s[k] != '\0')
	{
		while (s[k] == c)
			k++;
		save = k;
		while (s[k] != c && s[k] != '\0')
			k++;
		tab[i] = ft_strndup(&s[save], k - save);
		if (tab[i++] == 0)
			return (strarray_delete_all(tab), NULL);
	}
	tab[i] = NULL;
	return (tab);
}
