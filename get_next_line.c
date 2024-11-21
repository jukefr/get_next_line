/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kjullien <kjullien@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/21 18:47:05 by kjullien          #+#    #+#             */
/*   Updated: 2024/11/21 20:32:58 by kjullien         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

char	*get_next_line(int fd);
void	ft_lstadd_back(t_list **lst, t_list *new);
t_list	*ft_lstlast(t_list *lst);
t_list	*ft_lstnew(char content);
void	ft_lstclear(t_list **lst);
void	ft_lstdelone(t_list *lst);

void	ft_lstdelone(t_list *lst)
{
	if (!lst)
		return ;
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
t_list	*ft_lstnew(char chr)
{
	t_list	*r;

	r = malloc(sizeof(t_list));
	if (!r)
		return (NULL);
	r->chr = chr;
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

char	*get_next_line(int fd)
{
	char *buffer;
	size_t total_read_bytes;
	int read_bytes;
	char *final_string;
	size_t final_counter;
	t_list *lst;
	t_list *new;

	total_read_bytes = 0;
	while (1)
	{
		buffer = malloc(BUFFER_SIZE * sizeof(char));
		read_bytes = read(fd, buffer, BUFFER_SIZE);
		total_read_bytes += read_bytes;
		printf("read_bytes: %i, value: %c\n", read_bytes, buffer[0]);
		if (read_bytes == 0)
		{
			if (buffer)
				free(buffer);
			break ;
		}
		else if (read_bytes < 0)
		{
			if (buffer)
				free(buffer);
			return (NULL);
		}
		else
		{
			new = ft_lstnew(buffer[0]);
			ft_lstadd_back(&lst, new);

			if (buffer[0] == '\n')
			{
				break ;
				if (buffer)
					free(buffer);
			}
		}
	}

	final_counter = 0;
	while (lst)
	{
		final_string = malloc((total_read_bytes + 1) * sizeof(char));
		final_string[final_counter] = lst->chr;
		lst = lst->next;
		printf("counter: %zu, content: %c, total: %zu\n", final_counter,
			final_string[final_counter], total_read_bytes);
		final_counter++;
		if (final_counter == total_read_bytes)
		{
			final_string[total_read_bytes] = '\0';
			printf("string: '%s'\n", final_string);
			ft_lstclear(&lst);
			return (final_string);
		}
	}
	return (NULL);
}