/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 15:59:44 by boschwie          #+#    #+#             */
/*   Updated: 2025/10/07 15:59:44 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cube.h"
#include "constants.h"

int	render_game(t_context *ctxt)
{
	mlx_clear_window(ctxt->mlx->mlx, ctxt->mlx->mlx_win);
	mlx_string_put(ctxt->mlx->mlx, ctxt->mlx->mlx_win, 40, 40,
		0x00CCFFCC, "Rendering started (placeholder)");
	mlx_string_put(ctxt->mlx->mlx, ctxt->mlx->mlx_win, 40, 64,
		0x0099CCFF, "Press M to open the menu");
	return (SUCCESS);
}
