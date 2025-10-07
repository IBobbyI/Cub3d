/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_reader.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/05 15:53:28 by boschwie          #+#    #+#             */
/*   Updated: 2025/10/05 15:53:28 by boschwie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>

#include "constants.h"
#include "helpers.h"
#include "cube.h"

static void	init_state(struct s_collect_state *state)
{
	state->line = NULL;
	state->len = 0;
	state->cap = 0;
	state->lines = NULL;
	state->count = 0;
	state->caparr = 0;
	state->in_map = 0;
	state->maxw = 0;
}

static int	process_char(struct s_collect_state *state, char c)
{
	if (c == '\n')
	{
		if (append_char(&state->line, &state->len, &state->cap, '\0') == ERROR)
			return (ERROR);
		state->len--;
		if (is_map_line(state->line))
		{
			state->in_map = 1;
			if (push_line(&state->lines, &state->count,
					&state->caparr, state->line) == ERROR)
				return (ERROR);
			if (str_len(state->line) > state->maxw)
				state->maxw = str_len(state->line);
		}
		else if (state->in_map && state->line[0] != '\0')
			state->in_map = 0;
		free(state->line);
		state->line = NULL;
		state->len = 0;
		state->cap = 0;
	}
	else
	{
		if (append_char(&state->line, &state->len, &state->cap, c) == ERROR)
			return (ERROR);
	}
	return (SUCCESS);
}

static int	process_remaining(struct s_collect_state *state)
{
	if (state->line && state->len > 0)
	{
		if (append_char(&state->line, &state->len, &state->cap, '\0') == ERROR)
			return (ERROR);
		if (is_map_line(state->line))
		{
			if (push_line(&state->lines, &state->count,
					&state->caparr, state->line) == ERROR)
				return (ERROR);
			if (str_len(state->line) > state->maxw)
				state->maxw = str_len(state->line);
		}
		free(state->line);
	}
	return (SUCCESS);
}

static int	read_loop(int fd, struct s_collect_state *state)
{
	ssize_t	nr;
	char	buf[1024];
	size_t	i;

	nr = read(fd, buf, sizeof(buf));
	while (nr > 0)
	{
		i = 0;
		while (i < (size_t)nr)
		{
			if (process_char(state, buf[i]) == ERROR)
				return (ERROR);
			i++;
		}
		nr = read(fd, buf, sizeof(buf));
	}
	return (SUCCESS);
}

char	**collect_map_lines(const char *filename, size_t *out_count,
			size_t *out_maxw)
{
	int						fd;
	struct s_collect_state	state;

	init_state(&state);
	fd = open(filename, O_RDONLY);
	if (fd < 0)
	{
		basic_error("open failed");
		return (NULL);
	}
	if (read_loop(fd, &state) == ERROR)
	{
		free(state.line);
		close(fd);
		strarray_delete_all(state.lines);
		return (NULL);
	}
	if (process_remaining(&state) == ERROR)
	{
		close(fd);
		strarray_delete_all(state.lines);
		return (NULL);
	}
	close(fd);
	*out_count = state.count;
	*out_maxw = state.maxw;
	return (state.lines);
}
