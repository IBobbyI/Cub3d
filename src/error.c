/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 18:17:02 by boschwie          #+#    #+#             */
/*   Updated: 2025/09/24 14:26:11 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cube.h"
#include "helpers.h"

static void	prefix(void)
{
	write(2, "\033[1m\033[31mError : \033[0m", 21);
}

void	basic_error(char *msg)
{
	prefix();
	write (2, msg, str_len(msg));
	write (2, "\n", 1);
}
