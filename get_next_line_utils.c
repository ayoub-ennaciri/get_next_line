/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayennaci <ayennaci@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 11:15:23 by ayennaci          #+#    #+#             */
/*   Updated: 2026/12/10 14:52:54 by ayennaci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

void	clean(t_list **head)
{
	t_list	*tmp;

	tmp = NULL;
	while (*head && (*head)->cur == (*head)->buff + (*head)->r_byts)
	{
		tmp = (*head)->next;
		free(*head);
		*head = tmp;
		if (*head)
			(*head)->tail = tmp;
	}
}

t_list	*ls_new(t_list *head, int fd)
{
	t_list	*node;
	int		r_byts;

	node = malloc(sizeof(t_list));
	if (!node)
		return (NULL);
	r_byts = read(fd, node->buff, BUFFER_SIZE);
	if (r_byts <= 0)
		return (free(node), NULL);
	node->r_byts = r_byts;
	node->cur = node->buff;
	node->pos = node->buff;
	node->nl_index = -1;
	node->next = NULL;
	if (!head)
		node->tail = node;
	else
		node->tail = head;
	return (node);
}

t_list	*add_back(t_list *head, int fd)
{
	t_list	*node;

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
	while (node->cur < node->buff + node->r_byts)
	{
		if (*node->cur == '\n')
			return (node->nl_index = node->cur++ - node->buff);
		node->cur++;
	}
	return (node->nl_index = -1);
}
