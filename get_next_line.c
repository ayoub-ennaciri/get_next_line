/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayennaci <ayennaci@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 11:27:11 by ayennaci          #+#    #+#             */
/*   Updated: 2026/11/28 20:42:55 by ayennaci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

//void	clean(t_list *head)
//{
//	t_list	*tmp;

//	while (head)
//	{
//		tmp = head->next;
//		free(head->buff);
//		free(head->buff);
//		head = tmp;
//	}
//}

void	clean_until(t_list **head)
{
	t_list	*tmp;

	tmp = NULL;
	while (*head && (*head)->cursor == (*head)->buff + (*head)->read_bytes)
	{
		tmp = (*head)->next;
		free(*head);
		*head = tmp;
		if (*head)
			(*head)->tail = tmp;
	}
}

char	*give_me_line(t_list *start, t_list **head)
{
	t_list	*tmp;
	int		len;
	char	(*str), (*copy);

	len = 0;
	tmp = start;
	while (tmp && tmp->pos < tmp->cursor)
	{
		len += tmp->cursor - tmp->pos;
		tmp = tmp->next;
	}
	if (!len)
		return (NULL);
	str = malloc(len + 1);
	if (!str)
		return (NULL);
	tmp = start;
	copy = str;
	while (tmp)
	{
		while (tmp->pos < tmp->cursor)
			*copy++ = *tmp->pos++;
		if (!tmp->next)
			break;
		tmp = tmp->next;
	}
	*copy = '\0';
	//tmp = start;
	//while (tmp && tmp->pos == tmp->cursor)
	//	tmp = tmp->next;
	if (tmp)
		clean_until(head);
	return (str);
}

//static char *save (t_list *head, int fd)
//{

//}

char	*get_next_line(int fd)
{
	static t_list	*head;
	t_list			*start;
	char			*result;

	if (!head)
	{
		head = ls_new(head, fd);
		if (!(head))
			return (NULL);
	}
	start = NULL;
	while (1)
	{
		if (!start && head->tail &&head->tail->cursor < head->tail->buff + head->tail->read_bytes)
			start = head->tail;
		if (find_nl(head->tail) >= 0)
		{
			result = give_me_line(start, &head);
			if (!(result))
				return (clean_until(&head), NULL);
			return (result);
		}
		else if (!add_back(head, fd))
		{
			if (start)
				return (give_me_line(start, &head));
			return (clean_until(&head), NULL);
		}
	}
}
