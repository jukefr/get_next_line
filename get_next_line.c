/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kjullien <kjullien@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/21 18:47:05 by kjullien          #+#    #+#             */
/*   Updated: 2024/11/29 08:27:32 by kjullien         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

static ssize_t	g_bytes = 0;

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
	t_list	*lst;
	t_list	*new;
	ssize_t	j;
	int		has_found_newline;
	ssize_t	bytes_until_newline;

	(void)start_count;
	total_read_bytes = 0;
	has_found_newline = -1;
	bytes_until_newline = 0;
	lst = NULL;
	while (has_found_newline == -1)
	{
		buffer = malloc(BUFFER_SIZE * sizeof(char));
		read_bytes = read(fd, buffer, BUFFER_SIZE);
		total_read_bytes += read_bytes;
		printf("read_bytes: %zu, value: %s\n", read_bytes, buffer);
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
			new = ft_lstnew(buffer, read_bytes);
			ft_lstadd_back(&lst, new);
			j = 0;
			while (j < read_bytes)
			{
				printf("j: %zu\n", j);
				if (buffer[j] == '\n')
				{
					has_found_newline = j;
					break ;
				}
				bytes_until_newline++;
				j++;
			}
			// free(buffer);
		}
	}
	final_counter = 0;
	final_string = malloc((bytes_until_newline + 2) * sizeof(char));
	j = 0;
	while (lst && j < bytes_until_newline)
	{
		while (j < bytes_until_newline && lst->string[j])
		{
			final_string[j] = lst->string[j];
			j++;
		}
		lst = lst->next;
		g_bytes = bytes_until_newline;
	}
	final_string[j++] = '\n';
	final_string[j++] = '\0';
	(void)total_read_bytes;
	(void)final_counter;
	return (final_string);
}

char	*get_next_line(int fd)
{
	return (get_next_line_a(fd, 0));
}
