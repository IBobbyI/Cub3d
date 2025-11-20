/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cube.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 17:57:21 by boschwie          #+#    #+#             */
/*   Updated: 2025/11/20 15:36:42 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUBE_H
# define CUBE_H

# include <../mlx_linux/mlx.h>
# include <unistd.h>

# include "types.h"

/* Mlx related functions */
int			initialize_mlx(char *filename, t_context *ctxt);

/* Argument validation and Parsing */
int			validate_arguments(t_context *ctxt, char *filename);
int			get_map(char *filename, struct s_game *game);
int			get_textures(char *filename, t_map_info *map_info);
char		**pad_lines_to_map(char **lines, size_t count, size_t maxw);
int			find_and_set_player(struct s_game *game);
char		**collect_map_lines(const char *filename, size_t *out_count,
				size_t *out_maxw);
int			is_map_line(const char *s);

/* Free structures */
int			free_structs(t_context *ctxt);
void		free_mlx(t_context *ctxt);
void		free_map_info(t_map_info *mi);
void		free_map_grid(char **map, int height);

/* Key handling */
int			key_handler(int key, t_context *ctxt);

#endif /* CUBE_H */
