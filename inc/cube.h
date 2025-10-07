/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cube.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 17:57:21 by boschwie          #+#    #+#             */
/*   Updated: 2025/10/07 10:03:34 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUBE_H
# define CUBE_H

# include <../mlx_linux/mlx.h>
# include <unistd.h>
# include "types.h"

/* Structure initialization */
void		initialize_ctxt(t_context *ctxt, t_game *game, t_player *player);

/* Mlx related functions */
int			initialize_mlx(char *filename, t_context *ctxt);

/* Argument validation and Parsing */
int			validate_arguments(t_context *ctxt, char *filename);
int			get_map(char *filename, struct s_game *game);
int			get_textures(char *filename, t_map_info *map_info);
int			append_char(char **buf, size_t *len, size_t *cap, char c);
int			read_line(int fd, char **line, size_t *len, size_t *cap);

/* Free structures */
int			free_structs(t_context *ctxt);
void		free_mlx(t_context *ctxt);
void		free_map_info(t_map_info *mi);

/* Key handling */
int			key_handler(int key, t_context *ctxt);

#endif /* CUBE_H */
