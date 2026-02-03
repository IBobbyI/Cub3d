/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   constants.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 18:02:04 by boschwie          #+#    #+#             */
/*   Updated: 2026/02/03 14:54:31 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CONSTANTS_H
# define CONSTANTS_H

/*
 * Texture
 */
# define TEXTURE_COUNT 4

/*
 * Animations
 */
# define FRAMES_PER_STEP 24
# define MAX_FRAMES 8

/*
 * Colors
 */
# define MAGENTA 0x00FF00FF
# define ORANGE 0x00FF8800
# define RED 0x00FF0000
# define BLACK 0x00000000
# define SILVER 0x00C0C0C0
# define CYPRUS 0x00404040

/*
 * Minimap constants
 */
# define MINIMAP_SIZE 160
# define CELL_SIZE 8
# define OFFSET_X 20
# define OFFSET_Y 20
# define BORDER_THICKNESS 2

/*
 * Minimap colors
 */
# define BORDER_COLOR BLACK
# define FOV_COLOR ORANGE
# define PLAYER_COLOR RED
# define PLAYER_SIZE 3

/* Door colors (closed / open) */
# define DOOR_COLOR ORANGE
# define OPEN_DOOR_COLOR SILVER

/*
 * Minimap raycasting
 */
# define RAY_STEP 0.05

/*
 *Exit constants
 */
# define SUCCESS 0
# define ERROR 1

/*
 * Window dimensions
 */
# define WDW_HEIGHT 720
# define WDW_WIDTH 1280

/*
 * Key constants
 */
# define ESC 65307

/*
 * W A S D
 */
# define UP 119
# define LEFT 97
# define DOWN 115
# define RIGHT 100
# define KEY_E 101
# define KEY_P 112

/*
 * Arrows
 */
# define ARR_UP 65362
# define ARR_LEFT 65361
# define ARR_DOWN 65364
# define ARR_RIGHT 65363

#endif /* CONSTANTS_H */
