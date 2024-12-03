/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kjullien <kjullien@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/21 18:47:05 by kjullien          #+#    #+#             */
/*   Updated: 2024/12/03 04:23:49 by kjullien         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

char	*get_next_line(int fd)
{
	char		*buf;
	ssize_t		bytes_read;
	static char	*string;
	char		*found_char;
	char		*found;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (0);
	if (!string)
	{
		string = malloc(1 * sizeof(char));
		*string = 0;
	}
	if (!ft_strchr(string, '\n'))
	{
		while (1)
		{
			buf = malloc((BUFFER_SIZE + 1) * sizeof(char));
			bytes_read = read(fd, buf, BUFFER_SIZE);
			if (bytes_read == -1)
				return (NULL);
			if (bytes_read == 0)
				return (NULL);
			buf[bytes_read] = 0;
			string = ft_strjoin(string, buf);
			free(buf);
			if (ft_strchr(string, '\n'))
				break ;
		}
	}
	found_char = ft_strchr(string, '\n');
	found = ft_substr(string, 0, found_char - string + 1);
	string = found_char + 1;
	return (found);
}
