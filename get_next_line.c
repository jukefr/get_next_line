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

char	*ft_strchr(const char *s, int c)
{
	size_t	counter;

	counter = 0;
	while (s[counter])
	{
		if (s[counter] == (unsigned char)c)
		{
			return ((char *)(s + counter));
		}
		counter++;
	}
	if (s[counter] == '\0' && (unsigned char)c == '\0')
		return ((char *)(s + counter));
	return (NULL);
}

size_t	ft_strlen(const char *s)
{
	size_t	counter;

	counter = 0;
	while (s[counter])
	{
		counter++;
	}
	return (counter);
}

char	*ft_strjoin(char const *s1, char const *s2)
{
	size_t	s1_len;
	size_t	s2_len;
	char	*r;
	size_t	counter;

	s1_len = ft_strlen(s1);
	s2_len = ft_strlen(s2);
	r = malloc((s1_len + s2_len + 1) * sizeof(char));
	if (!r)
		return (NULL);
	counter = 0;
	while (counter < s1_len)
	{
		*(r + counter) = *(s1 + counter);
		counter++;
	}
	while (counter < s2_len + s1_len)
	{
		*(r + counter) = *(s2 + counter - s1_len);
		counter++;
	}
	*(r + counter) = '\0';
	return (r);
}

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	size_t	s_len;
	size_t	counter;
	char	*r;
	size_t	r_size;

	s_len = ft_strlen(s);
	if (s_len - start < len)
		r_size = s_len - start;
	else
		r_size = len;
	r = malloc((r_size + 1) * sizeof(char));
	if (!r)
		return (NULL);
	counter = 0;
	while (counter < r_size)
	{
		*(r + counter) = *(s + start + counter);
		counter++;
	}
	*(r + counter) = '\0';
	return (r);
}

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
		found_char = ft_strchr(string, '\n');
		if (found_char)
		{
			break ;
		}
	}
	found = ft_substr(string, 0, string - found_char);
	string = ft_substr(string, string - found_char, ft_strlen(string) - (string
				- found_char));
	return (found);
}
