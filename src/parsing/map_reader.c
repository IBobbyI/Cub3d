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

/* Removes trailing newline and carriage return characters from string */
static void	strip_eol(char *s)
{
	size_t	len;

	if (!s)
		return ;
	len = str_len(s);
	while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r'))
	{
		s[len - 1] = '\0';
		len--;
	}
}

/* Frees linked list nodes but keeps the content pointers intact */
static void	clear_nodes_keep_content(t_list **head)
{
	t_list	*cur;
	t_list	*next;

	if (!head || !*head)
		return ;
	cur = *head;
	while (cur)
	{
		next = cur->next;
		free(cur);
		cur = next;
	}
	*head = NULL;
}

/* Converts linked list of strings to null-terminated array */
static char	**list_to_array(t_list *head, size_t *out_count)
{
	size_t	n;
	size_t	i;
	char	**arr;
	t_list	*cur;

	n = lst_size(head);
	arr = malloc(sizeof(char *) * (n + 1));
	if (!arr)
		return (NULL);
	i = 0;
	cur = head;
	while (cur)
	{
		arr[i++] = (char *)cur->content;
		cur = cur->next;
	}
	arr[i] = NULL;
	*out_count = n;
	return (arr);
}

/* Reads map lines from file and returns them as string array */
char	**collect_map_lines(const char *filename, size_t *out_count,
			size_t *out_maxw)
{
	int		fd;
	char	*line;
	t_list	*head;
	t_list	*node;
	size_t	maxw;
	int		in_map;
	char	**arr;
	t_list	*next;

	*out_count = 0;
	*out_maxw = 0;
	head = NULL;
	maxw = 0;
	in_map = 0;
	fd = open(filename, O_RDONLY);
	if (fd < 0)
	{
		basic_error("open failed");
		return (NULL);
	}
	line = get_next_line(fd);
	while (line != NULL)
	{
		strip_eol(line);
		if (is_map_line(line))
		{
			in_map = 1;
			node = lst_new(str_dup(line));
			if (!node || !node->content)
			{
				if (node)
					free(node);
				basic_error("Allocation failed");
				while (head)
				{
					next = head->next;
					free(head->content);
					free(head);
					head = next;
				}
				free(line);
				close(fd);
				return (NULL);
			}
			lst_add_back(&head, node);
			if (str_len(node->content) > maxw)
				maxw = str_len(node->content);
		}
		else if (in_map && line[0] != '\n' && line[0] != '\0')
		{
			free(line);
			break ;
		}
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	if (!head)
		return (NULL);
	arr = list_to_array(head, out_count);
	clear_nodes_keep_content(&head);
	*out_maxw = maxw;
	return (arr);
}
