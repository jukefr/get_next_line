/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kjullien <kjullien@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/21 18:47:05 by kjullien          #+#    #+#             */
/*   Updated: 2024/11/21 19:53:16 by kjullien         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

char	*get_next_line(int fd);

char	*get_next_line(int fd)
{
	char *buffer;
	size_t total_read_bytes;
	int read_bytes;
	char *final_string;
	int final_counter;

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
		else if (buffer[0] == '\n')
		{
			break ;
			if (buffer)
				free(buffer);
		}
	}

	final_counter = 0;
	while (total_read_bytes--)
	{
		buffer = malloc(BUFFER_SIZE * sizeof(char));
		final_string = malloc((total_read_bytes + 1) * sizeof(char));
		read_bytes = read(fd, buffer, BUFFER_SIZE);
		final_string[final_counter] = buffer[0];
		printf("total_read_bytes: %zu, value: %c\n", total_read_bytes,
			buffer[0]);
		if (buffer)
			free(buffer);
		final_counter++;
		if (total_read_bytes == 1)
		{
			final_string[final_counter + 1] = 0;
			return (final_string);
		}
	}
	return (NULL);
}