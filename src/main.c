/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/30 17:34:27 by boschwie          #+#    #+#             */
/*   Updated: 2025/09/24 11:55:01 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cube.h"
#include "types.h"
#include "helpers.h"
#include "constants.h"

int	main(int ac, char **av)
{
	int			error;
	t_context	*ctxt;

	error = 0;
	ctxt = malloc(sizeof(t_context));
	if (ac != 2)
	{
		basic_error("Expecting path to map file");
		return (ERROR);
	}
	else
		error = validate_arguments(av[1]);
	if (!error)
	{
		initialize_mlx(av[1], ctxt);
		mlx_hook(ctxt->mlx.mlx_win, 2, 1, key_handler, ctxt);
		mlx_hook(ctxt->mlx.mlx_win, 17, 0, free_mlx, ctxt);
		mlx_loop(ctxt->mlx.mlx);
	}
	free(ctxt);
	return (SUCCESS);
}
