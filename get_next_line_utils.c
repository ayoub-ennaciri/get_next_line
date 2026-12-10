/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayennaci <ayennaci@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 11:15:23 by ayennaci          #+#    #+#             */
/*   Updated: 2026/11/28 19:58:38 by ayennaci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

t_list	*ls_new(t_list *head, int fd)
{
	t_list	*node;
	int		read_bytes;

	node = malloc(sizeof(t_list));
	if (!node)
		return (NULL);
	read_bytes = read(fd, node->buff, BUFFER_SIZE);
	if (read_bytes <= 0)
		return (free(node), NULL);
	node->read_bytes = read_bytes;
	node->cursor = node->buff;
	node->pos = node->buff;
	node->nl_index = -1;
	node->next = NULL;
	if (!head)
		node->tail = node;
	else
		node->tail = head;
	return (node);
}

t_list	*get_last(t_list *head)
{
	while (head)
	{
		if (!head->next)
			return (head);
		head = head->next;
	}
	return (NULL);
}

t_list	*add_back(t_list *head, int fd)
{
	t_list *node;

	node = ls_new(head, fd);
	head->tail->next = node;
	head->tail = node;
	
	if (!head->next)
		return (NULL);
	return (head->next);
}

int	find_nl(t_list *node)
{
	if (!node)
		return (1);
	while (node->cursor < node->buff + node->read_bytes)
	{
		if (*node->cursor == '\n')
			return (node->nl_index = node->cursor++ - node->buff);
		node->cursor++;
	}
	return (node->nl_index = -1);
}
