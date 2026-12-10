/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayennaci <ayennaci@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 14:53:12 by ayennaci          #+#    #+#             */
/*   Updated: 2026/12/10 21:26:38 by ayennaci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H
# define BUFFER_SIZE 1024

# include <stdlib.h>
# include <unistd.h>

typedef struct t_list
{
	char			buff[BUFFER_SIZE];
	char			*cur;
	char			*pos;
	int				nl_index;
	int				r_byts;
	struct t_list	*next;
	struct t_list	*tail;
}	t_list;

void			clean(t_list **head);
char			*get_next_line(int fd);
t_list			*ls_new(t_list *head, int fd);
t_list			*add_back(t_list *head, int fd);
int				find_nl(t_list *node);

#endif