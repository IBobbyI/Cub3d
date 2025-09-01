/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cube.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 17:57:21 by boschwie          #+#    #+#             */
/*   Updated: 2025/09/01 18:06:43 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUBE_H
# define CUBE_H

# include <../mlx_linux/mlx.h>
# include <unistd.h>
# include <stdio.h>
# include <stdlib.h>
# include <math.h>
# include <sys/time.h>

# include "types.h"

/* Mlx related functions */
int		initialize_mlx(char *filename, t_context *ctxt);
int		free_mlx(t_context *ctxt);

/* Argument validation and Parsing */
int		validate_arguments(char *filename);

/* Key handling */
int		key_handler(int key, t_context *ctxt);

#endif	/*CUBE_H*/
