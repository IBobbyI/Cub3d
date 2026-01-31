/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 17:57:21 by boschwie          #+#    #+#             */
/*   Updated: 2026/01/31 11:09:48 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUBE_H
# define CUBE_H

# include <../mlx_linux/mlx.h>
# include <unistd.h>

# include "types.h"
# include "raycast.h"

/* Structure initialization */
void		initialize_ctxt(t_context *ctxt, t_game *game, t_player *player);

/* Mlx related functions */
int			initialize_mlx(char *filename, t_context *ctxt);

/* App/menu loop and control */
int			game_loop(t_context *ctxt);
int			init_player_and_textures(t_context *ctxt);
void		reset_mouse_state(t_context *ctxt);
int			attempt_start_game(t_context *ctxt);

/* Argument validation and Parsing */
int			validate_arguments(t_context *ctxt, char *filename);
int			get_map(char *filename, struct s_game *game);
int			get_textures(char *filename, t_map_info *map_info);
int			append_char(char **buf, size_t *len, size_t *cap, char c);
int			read_line(int fd, char **line, size_t *len, size_t *cap);
char		**pad_lines_to_map(char **lines, size_t count, size_t maxw);
int			find_and_set_player(struct s_game *game);
char		**collect_map_lines(const char *filename, size_t *out_count,
				size_t *out_maxw);
int			is_map_line(const char *s);
int			push_line(char ***arr, size_t *count, size_t *cap,
				const char *line);

/* Parsing - RGB and color parsing */
int			parse_rgb_triplet(const char *s, int *out_color);

/* Parsing - texture and color config */
int			set_color(struct s_map_info *map_info, char **parts,
				int *found_colors);
int			texture_index(char *key);
int			set_texture(struct s_map_info *map_info, char **parts, int *found);
int			process_config_line(char *line, struct s_map_info *map_info,
				int *found_textures, int *found_colors);

/* Parsing - validation */
int			validate_config(struct s_map_info *map_info, int found_textures,
				int found_colors, char *filename);
int			validate_map_closed(struct s_game *game);

/* Rendering */
int			render_game(t_context *ctxt);
int			render_raycast(t_context *ctxt);
void		draw_minimap(t_context *ctxt);

/* Textures (XPM) */
int			load_xpm_into_texture(t_mlx *mlx, const char *path, t_texture *out);
int			load_anim_frames(t_context *ctxt);
void		destroy_texture(t_mlx *mlx, t_texture *tex);
int			draw_texture(t_context *ctxt, t_texture *tex, int x, int y);

/* Free structures */
int			free_structs(t_context *ctxt);
void		cleanup_context(t_context *ctxt);
void		free_mlx(t_context *ctxt);
void		free_map_info(t_map_info *mi);
void		free_map_grid(char **map, int height);

/* Key handling */
int			key_handler(int key, t_context *ctxt);
int			key_release_handler(int key, t_context *ctxt);

/* Mouse handling */
int			mouse_motion_handler(int x, int y, t_context *ctxt);

/* Player movement */
void		move_forward_backward(t_context *ctxt, t_player *pl);
void		move_left_right(t_context *ctxt, t_player *pl);

/* Player rotation */
void		rotate_player(t_player *pl, double angle);
void		apply_rotation(t_player *pl);

/* Door system */
void		init_doors(t_game *game);
void		toggle_door(t_context *ctxt);
int			is_door_open(t_game *game, int x, int y);
int			should_door_block(t_context *ctxt, int x, int y);

#endif /* CUBE_H */
