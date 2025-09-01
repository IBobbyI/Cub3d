/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   types.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 18:01:00 by boschwie          #+#    #+#             */
/*   Updated: 2025/09/01 18:32:30 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef TYPES_H
# define TYPES_H

typedef struct s_pos
{
	float	x;
	float	y;
	float	z;
}			t_pos;

typedef struct s_mlx
{
	void		*mlx;
	void		*mlx_win;
	void		*img;
	char		*addr;
	int			bits_per_pixel;
	int			line_length;
	int			endian;
}				t_mlx;

typedef struct s_game
{
	int				height;
	int				width;
	char			**map;
	char			**map_dup;
	struct s_pos	starting_position;
}			t_game;

typedef struct s_player
{
	struct s_pos	player_pos;
	struct s_pos	player_dir;
}			t_player;

typedef struct s_context
{
	struct s_mlx	mlx;
	struct s_game	game;
}			t_context;

#endif	/*TYPES_H*/
