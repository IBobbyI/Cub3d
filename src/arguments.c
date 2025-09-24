/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   arguments.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 16:24:28 by boschwie          #+#    #+#             */
/*   Updated: 2025/09/24 11:55:47 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <fcntl.h>

#include "cube.h"
#include "helpers.h"
#include "constants.h"

int	check_extension(char *filename)
{
	size_t	len;
	int		fd;
	char	buf;

	len = str_len(filename);
	if (filename[len - 1] != 'b' || filename[len - 2] != 'u' || filename[len
		- 3] != 'c' || filename[len - 4] != '.')
	{
		return (ERROR);
	}
	fd = open(filename, O_RDONLY);
	if (fd == -1)
		return (ERROR);
	if (read(fd, &buf, 0) == -1 || read(fd, &buf, 1) == 0)
		return (ERROR);
	close(fd);
	return (SUCCESS);
}

int	validate_arguments(char *filename)
{
	if (!filename)
		return (ERROR);
	if (check_extension(filename))
		return (ERROR);
	return (SUCCESS);
}
