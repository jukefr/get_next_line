/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kjullien <kjullien@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/21 18:47:13 by kjullien          #+#    #+#             */
/*   Updated: 2024/12/03 04:25:49 by kjullien         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>

char	*ft_strchr(const char *s, int c)
{
	size_t	counter;

	if (s == NULL)
		return (NULL);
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

	if (!s)
		return (0);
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

char	*ft_strdup(const char *s)
{
	char	*result;
	size_t	s_size;
	size_t	counter;

	s_size = ft_strlen(s);
	result = malloc((s_size + 1) * sizeof(char));
	if (!result)
		return (NULL);
	counter = 0;
	while (counter < s_size + 1)
	{
		*(char *)(result + counter) = *(char *)(s + counter);
		counter++;
	}
	return (result);
}
