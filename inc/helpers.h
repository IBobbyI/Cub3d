/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helpers.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 18:03:25 by boschwie          #+#    #+#             */
/*   Updated: 2025/10/05 16:13:44 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef HELPERS_H
# define HELPERS_H

# include <unistd.h>

/* Basic error function */
void		basic_error(char *msg);

/* Character related helpers */
int			is_whitespace(char c);

/* String related functions */
size_t		str_len(char *str);
int			str_cmp(char *s1, char *s2);
char		*str_trim(char *str);
char		*str_dup(const char *s);

/* Memory management functions */
void		*mem_set(void *s, int c, size_t n);

char		**split(char *s, char c);

/* String array related functions */
size_t		strarray_size(char **array);
void		strarray_delete_all(char **array);

#endif /* HELPERS_H */
