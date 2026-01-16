/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   types.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 18:01:00 by boschwie          #+#    #+#             */
/*   Updated: 2026/01/16 10:00:31 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef TYPES_H
# define TYPES_H

/* Basic 3d position structure */
typedef struct s_pos
{
	float				x;
	float				y;
	float				z;
}						t_pos;

/* Basic vector structure */
typedef struct s_vec
{
	float				x;
	float				y;
}						t_vec;

/* Contains info on retrieved texture data from input file */
typedef struct s_texture
{
	char				*path;
	void				*img;
	char				*addr;
	int					width;
	int					height;
	int					bits_per_pixel;
	int					line_length;
	int					endian;
}						t_texture;

/* Contains all mlx data */
typedef struct s_mlx
{
	void				*mlx;
	void				*mlx_win;
	void				*img;
	char				*addr;
	int					bits_per_pixel;
	int					line_length;
	int					endian;
	int					screen_width;
	int					screen_height;
}						t_mlx;

/* Used to collect map info */
struct s_collect_state
{
	char	*line;
	size_t	len;
	size_t	cap;
	char	**lines;
	size_t	count;
	size_t	caparr;
	int		in_map;
	size_t	maxw;
};

/* Contains map info retrieved from input file */
typedef struct s_map_info
{
	char				*filename;
	struct s_texture	textures[4];
	struct s_texture	door_texture;
	int					floor_color;
	int					ceiling_color;
}						t_map_info;

/* Contains overall game data */
typedef struct s_game
{
	int					height;
	int					width;
	char				**map;
	char				**map_dup;
	struct s_pos		starting_position;
	char				starting_direction;
	struct s_map_info	map_info;
	char				**door_open_state;
}						t_game;

/* Contains playr information */
typedef struct s_player
{
	struct s_pos		pos;
	struct s_vec		dir;
	struct s_vec		plane;
	float				move_speed;
	float				rot_speed;
	int					moving_forward;
	int					moving_backward;
	int					moving_left;
	int					moving_right;
	int					turning_left;
	int					turning_right;
	int					action_key;
	int					mouse_x;
	int					mouse_y;
	float				mouse_sensitivity;
}						t_player;

typedef enum e_app_state
{
	APP_MENU,
	APP_PLAYING,
	APP_PAUSED
}						t_app_state;

typedef enum e_menu_page
{
	MENU_MAIN,
	MENU_START,
	MENU_HELP,
	MENU_SETTINGS
}						t_menu_page;

typedef struct s_menu
{
	int					open;
	int					selected;
	t_menu_page			page;
	t_texture			img_bg;
	t_texture			img_title;
	t_texture			img_item_start;
	t_texture			img_item_help;
	t_texture			img_item_settings;
	t_texture			img_item_quit;
	t_texture			img_selector;
}						t_menu;

/* Main structure containing needed data for program to run */
typedef struct s_context
{
	struct s_mlx		*mlx;
	struct s_game		*game;
	struct s_player		*player;
	t_app_state			state;
	struct s_menu		menu;
	int					texture_pack;
	char				*pending_map_path;
}						t_context;

#endif /* TYPES_H */
