/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayennaci <ayennaci@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 20:52:22 by ayennaci          #+#    #+#             */
/*   Updated: 2026/12/10 21:16:03 by ayennaci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"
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

char	*function(int fd, t_list **head)
{
	t_list			*strt;
	char			*result;

	if (!*head && !init_head(head, fd))
		return (NULL);
	strt = NULL;
	while (1)
	{
		if (!strt && (*head)->tl->cur < (*head)->tl->buff + (*head)->tl->r_byts)
			strt = (*head)->tl;
		if (find_nl((*head)->tl) >= 0)
		{
			result = give_me_line(strt, head);
			if (!(result))
				return (clean(head), NULL);
			return (result);
		}
		else if (!add_back(*head, fd))
		{
			if (strt)
				return (give_me_line(strt, head));
			return (clean(head), NULL);
		}
	}
}

char	*get_next_line(int fd)
{
	static t_list	*arry[1024];

	if (fd < 0 || fd >= 1024 || BUFFER_SIZE <= 0)
		return (NULL);
	return (function(fd, &arry[fd]));
}
