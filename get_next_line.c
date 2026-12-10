/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayennaci <ayennaci@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 11:27:11 by ayennaci          #+#    #+#             */
/*   Updated: 2026/12/10 21:35:31 by ayennaci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

void	help(t_list *tmp, char *str, t_list **head)
{
	while (tmp)
	{
		while (tmp->pos < tmp->cur)
			*str++ = *tmp->pos++;
		if (!tmp->next)
			break ;
		tmp = tmp->next;
	}
	*str = '\0';
	if (tmp)
		clean(head);
}

char	*give_me_line(t_list *start, t_list **head)
{
	t_list	*tmp;
	int		len;
	char	(*str);

	len = 0;
	tmp = start;
	while (tmp && tmp->pos < tmp->cur)
	{
		len += tmp->cur - tmp->pos;
		tmp = tmp->next;
	}
	if (!len)
		return (NULL);
	str = malloc(len + 1);
	if (!str)
		return (NULL);
	help(start, str, head);
	return (str);
}

t_list	*init_head(t_list **head, int fd)
{
	*head = ls_new(*head, fd);
	if (!(*head))
		return (NULL);
	return (*head);
}

char	*get_next_line1(int fd)
{
	static t_list	*head;
	t_list			*start;
	char			*result;

	if (!head && !init_head(&head, fd))
		return (NULL);
	start = NULL;
	while (1)
	{
		if (!start && head->tail->cur < head->tail->buff + head->tail->r_byts)
			start = head->tail;
		if (find_nl(head->tail) >= 0)
		{
			result = give_me_line(start, &head);
			if (!(result))
				return (clean(&head), NULL);
			return (result);
		}
		else if (!add_back(head, fd))
		{
			if (start)
				return (give_me_line(start, &head));
			return (clean(&head), NULL);
		}
	}
}

char	*get_next_line(int fd)
{
	if (fd < 0 || fd >= 1024 || BUFFER_SIZE <= 0)
		return (NULL);
	return (get_next_line1(fd));
}
