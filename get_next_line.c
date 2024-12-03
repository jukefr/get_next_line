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

int	multi_free(void *ptr1, void *ptr2)
{
	free(ptr1);
	free(ptr2);
	return (0);
}

int	string_until_newline(char **str, int fd)
{
	char	*buf;
	ssize_t	byt;
	char	*fnd;
	char	*tmp;

	buf = NULL;
	fnd = ft_strchr(*str, '\n');
	while (!fnd)
	{
		buf = malloc((BUFFER_SIZE + 1) * sizeof(char));
		if (!buf)
			return (0);
		byt = read(fd, buf, BUFFER_SIZE);
		if (byt == -1)
			return (multi_free(buf, NULL));
		if (byt == 0)
		{
			free(buf);
			break ;
		}
		buf[byt] = '\0';
		tmp = *str;
		*str = ft_strjoin(*str, buf);
		multi_free(tmp, buf);
		if (!str)
			return (0);
		fnd = ft_strchr(*str, '\n');
	}
	return (byt);
}

char	*extract_single_line(char **fnd, char **str, char **ln)
{
	char	*tmp;

	if (*fnd)
	{
		*ln = ft_substr(*str, 0, *fnd - *str + 1);
		if (!*ln)
			return (NULL);
		tmp = *str;
		*str = ft_strdup(*fnd + 1);
		free(tmp);
	}
	else
	{
		*ln = ft_strdup(*str);
		free(*str);
		*str = NULL;
	}
	return (*ln);
}

char	*get_next_line(int fd)
{
	static char	*str;
	char		*fnd;
	char		*ln;
	int			byt;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	if (!str)
	{
		str = malloc(1 * sizeof(char));
		if (!str)
			return (NULL);
		*str = '\0';
	}
	byt = string_until_newline(&str, fd);
	if (!str || !byt)
	{
		free(str);
		return (NULL);
	}
	fnd = ft_strchr(str, '\n');
	ln = NULL;
	extract_single_line(&fnd, &str, &ln);
	if (!fnd && *str == 0)
	{
		free(str);
		return (NULL);
	}
	return (ln);
}


#include <fcntl.h>
#include <stdio.h>

int	main(void)
{
	int		fd;
	char	*result;

	fd = open("testing.txt", O_RDONLY);
	while (1)
	{
		result = get_next_line(fd);
		if (result == NULL)
			break ;
		printf("%s", result);
		free(result);
	}
}

