/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/24 12:22:32 by boschwie          #+#    #+#             */
/*   Updated: 2025/09/24 14:18:05 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>

#include "constants.h"
#include "cube.h"

int	get_textures(char *filename)
{
	int		fd;
	char	*buf;

	(void)buf;
	fd = open(filename, O_RDONLY);
	if (fd != -1 && fd != 0)
		printf("File opened\n");
	close(fd);
	return (SUCCESS);
}
