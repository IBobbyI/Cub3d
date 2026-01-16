/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   debug.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/24 15:37:22 by boschwie          #+#    #+#             */
/*   Updated: 2025/11/20 15:55:04 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef DEBUG_H
# define DEBUG_H

# include <stddef.h>
# include <stdio.h>
# include <unistd.h>

# include "types.h"

# define PREF "\e[7m DEBUG \e[m "
# define QUOTE "\e[2m\"\e[m"

# define QUOTE_STR(s) QUOTE s QUOTE
void	print_map_info(t_game *game);
void	print_fd_count(const char *tag);

#endif /* DEBUG_H*/
