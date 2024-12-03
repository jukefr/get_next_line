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

void	*clean(void *ptr1, void *ptr2)
{
	free(ptr1);
	free(ptr2);
	return (NULL);
}

char	*logic(char **str, int fd)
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
			return (NULL);
		byt = read(fd, buf, BUFFER_SIZE);
		if (byt == -1)
			return (clean(buf, NULL));
		if (byt == 0)
			break ;
		buf[byt] = '\0';
		tmp = *str;
		*str = ft_strjoin(*str, buf);
		clean(tmp, buf);
		if (!str)
			return (NULL);
		fnd = ft_strchr(*str, '\n');
	}
	return (*str);
}

char	*logic2(char **fnd, char **str, char **ln)
{
	char	*tmp;

	if (*fnd)
	{
		*ln = ft_substr(*str, 0, *fnd - *str + 1);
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

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	if (!str)
	{
		str = malloc(1 * sizeof(char));
		if (!str)
			return (NULL);
		*str = '\0';
	}
	str = logic(&str, fd);
	if (!str)
		return (NULL);
	fnd = ft_strchr(str, '\n');
	ln = NULL;
	logic2(&fnd, &str, &ln);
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
		printf("%s", result);
		if (result == NULL)
			break ;
		free(result);
	}
}
