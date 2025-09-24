/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cube.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 17:57:21 by boschwie          #+#    #+#             */
/*   Updated: 2025/09/24 16:07:12 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUBE_H
# define CUBE_H

# include <../mlx_linux/mlx.h>

# include "types.h"

/* Structure initialization */
void		initialize_ctxt(t_context *ctxt, t_game *game, t_player *player);

/* Mlx related functions */
int			initialize_mlx(char *filename, t_context *ctxt);

/* Argument validation and Parsing */
int			validate_arguments(t_context *ctxt, char *filename);
int			get_textures(char *filename, t_map_info *map_info);

/* Free structures */
int			free_structs(t_context *ctxt);
void		free_mlx(t_context *ctxt);
void		free_map_info(t_map_info *mi);

/* Key handling */
int			key_handler(int key, t_context *ctxt);

#endif /* CUBE_H */
