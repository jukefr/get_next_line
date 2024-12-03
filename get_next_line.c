/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kjullien <kjullien@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/21 18:47:05 by kjullien          #+#    #+#             */
/*   Updated: 2024/12/03 02:47:15 by kjullien         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

static ssize_t	g_bytes_offset = 0;
static t_list	*g_lst = NULL;
static void		*g_lst_start = NULL;

char			*get_next_line(int fd);
void			ft_lstadd_back(t_list **lst, t_list *new);
t_list			*ft_lstlast(t_list *lst);
t_list			*ft_lstnew(char *string, size_t bytes_read);
void			ft_lstclear(t_list **lst);
void			ft_lstdelone(t_list *lst);

void	ft_lstdelone(t_list *lst)
{
	if (!lst)
		return ;
	free(lst->string);
	free(lst);
	return ;
}

void	ft_lstclear(t_list **lst)
{
	t_list	*current;
	t_list	*next;

	if (!lst)
		return ;
	current = *lst;
	while (current)
	{
		next = current->next;
		ft_lstdelone(current);
		current = next;
	}
	*lst = NULL;
	return ;
}
t_list	*ft_lstnew(char *string, size_t bytes_read)
{
	t_list	*r;

	r = malloc(sizeof(t_list));
	if (!r)
		return (NULL);
	r->string = string;
	r->bytes_read = bytes_read;
	r->next = NULL;
	return (r);
}

t_list	*ft_lstlast(t_list *lst)
{
	if (!lst)
		return (NULL);
	while (lst->next)
		lst = lst->next;
	return (lst);
}

void	ft_lstadd_back(t_list **lst, t_list *new)
{
	t_list	*last;

	if (!lst || !new)
		return ;
	if (!*lst)
	{
		*lst = new;
		return ;
	}
	last = ft_lstlast(*lst);
	last->next = new;
	return ;
}

char	*get_next_line_a(int fd, size_t start_count)
{
	char	*buffer;
	size_t	total_read_bytes;
	ssize_t	read_bytes;
	char	*final_string;
	size_t	final_counter;
	t_list	*new;
	ssize_t	counter_final_string;
	ssize_t	bytes_until_newline;
	int		counter_current_list;
	ssize_t	counter_skip;
	ssize_t	starting_counter;
	t_list	*starting_list;

	// read until the end
	g_lst = g_lst_start;
	total_read_bytes = 0;
	while (1)
	{
		buffer = malloc(BUFFER_SIZE * sizeof(char));
		read_bytes = read(fd, buffer, BUFFER_SIZE);
		total_read_bytes += read_bytes;
		if (read_bytes == 0)
		{
			free(buffer);
			break ;
		}
		// error
		else if (read_bytes < 0)
		{
			if (buffer)
				free(buffer);
			return (NULL);
		}
		else
		{
			new = ft_lstnew(buffer, read_bytes);
			ft_lstadd_back(&g_lst, new);
			if (!g_lst_start)
				g_lst_start = new;
		}
	}
	// skip already read
	counter_skip = 0;
	counter_current_list = 0;
	while (counter_skip < g_bytes_offset)
	{
		if (g_lst->bytes_read + counter_skip < g_bytes_offset)
		{
			counter_skip += g_lst->bytes_read;
			g_lst = g_lst->next;
		}
		else
		{
			counter_current_list = g_bytes_offset - counter_skip;
			counter_skip += counter_current_list;
		}
	}
	// read until newline
	bytes_until_newline = 0;
	starting_counter = counter_current_list;
	starting_list = g_lst;
	while (1)
	{
		if (g_lst->string[counter_current_list] == '\n')
			break ;
		if (g_lst->string[counter_current_list] == 0)
		{
			g_lst = g_lst->next;
			counter_current_list = 0;
		}
		else
		{
			bytes_until_newline++;
			counter_current_list++;
		}
	}
	g_lst = starting_list;
	counter_current_list = starting_counter;
	// create string until newline
	final_counter = 0;
	final_string = malloc((bytes_until_newline + 2) * sizeof(char));
	counter_final_string = 0;
	while (counter_final_string <= bytes_until_newline)
	{
		final_string[counter_final_string] = g_lst->string[counter_current_list];
		counter_final_string++;
		counter_current_list++;
		if (g_lst->string[counter_current_list] == 0)
		{
			g_lst = g_lst->next;
			counter_current_list = 0;
		}
	}
	final_string[counter_final_string] = '\0';
	//g_bytes_offset += bytes_until_newline + 1;
	g_bytes_offset += bytes_until_newline;
	(void)total_read_bytes;
	(void)final_counter;
	(void)start_count;
	return (final_string);
}

char	*get_next_line(int fd)
{
	return (get_next_line_a(fd, 0));
}
