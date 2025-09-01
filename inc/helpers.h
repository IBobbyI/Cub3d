/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helpers.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 18:03:25 by boschwie          #+#    #+#             */
/*   Updated: 2025/09/01 18:31:44 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef HELPERS_H
# define HELPERS_H

# include <unistd.h>

/* Basic error function */
void		basic_error(char *msg);

/* String related functions */
size_t		str_len(char *str);

#endif	/*HELPERS_H*/
