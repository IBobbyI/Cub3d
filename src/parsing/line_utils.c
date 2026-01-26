/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   line_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 10:04:30 by boschwie          #+#    #+#             */
/*   Updated: 2025/10/07 10:04:30 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <stdlib.h>

#include "constants.h"
#include "cube.h"

/* Appends a character to buffer, reallocating if needed */
int	append_char(char **buf, size_t *len, size_t *cap, char c)
{
	char	*new;
	size_t	i;
	size_t	new_cap;
	int		rc;

	rc = SUCCESS;
	if (*len + 1 >= *cap)
	{
		if (*cap == 0)
			new_cap = 128;
		else
			new_cap = (*cap * 2);
		new = malloc(new_cap);
		if (!new)
			rc = ERROR;
		else
		{
			i = 0;
			while (i < *len)
			{
				new[i] = (*buf)[i];
				i++;
			}
			if (*buf)
				free(*buf);
			*buf = new;
			*cap = new_cap;
		}
	}
	if (rc == SUCCESS)
		(*buf)[(*len)++] = c;
	return (rc);
}

// /* Reads a line from file descriptor into dynamically allocated buffer */
// int	read_line(int fd, char **line, size_t *len, size_t *cap)
// {
// 	ssize_t	nr;
// 	char	c;
// 	int		rc;

// 	while (1)
// 	{
// 		nr = read(fd, &c, 1);
// 		if (nr < 0)
// 			return (-1);
// 		if (nr == 0)
// 		{
// 			if (*len > 0)
// 			{
// 				rc = append_char(line, len, cap, '\0');
// 				if (rc == ERROR)
// 					return (-1);
// 				return (1);
// 			}
// 			else
// 				return (0);
// 		}
// 		if (c == '\n')
// 		{
// 			rc = append_char(line, len, cap, '\0');
// 			if (rc == ERROR)
// 				return (-1);
// 			return (1);
// 		}
// 		else
// 		{
// 			rc = append_char(line, len, cap, c);
// 			if (rc == ERROR)
// 				return (-1);
// 		}
// 	}
// }
