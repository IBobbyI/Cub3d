/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cube.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 17:57:21 by boschwie          #+#    #+#             */
/*   Updated: 2025/09/24 13:51:48 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUBE_H
# define CUBE_H

# include <../mlx_linux/mlx.h>

# include "types.h"

/* Structure initialization */
void		initialize_ctxt(t_context *ctxt, t_game *game, t_player *player);

/* Mlx related functions */
int		initialize_mlx(char *filename, t_context *ctxt);
int		free_mlx(t_context *ctxt);

/* Argument validation and Parsing */
int		validate_arguments(char *filename);
int		get_textures(char *filename);

/* Key handling */
int		key_handler(int key, t_context *ctxt);

#endif	/*CUBE_H*/
