/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clrenaul <clrenaul@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 14:42:59 by clrenaul          #+#    #+#             */
/*   Updated: 2026/11/26 17:27:03 by clrenaul         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <stdlib.h>
#include "get_next_line.h"

static char	*loop_read(char *remain, int fd, ssize_t n, char *buf)
{
	char	*tmp;

	while (n > 0 && (remain == NULL || verif_char(remain) == 0))
	{
		n = read(fd, buf, BUFFER_SIZE);
		if (n == -1)
		{
			free(buf);
			free(remain);
			remain = NULL;
			return (NULL);
		}
		buf[n] = '\0';
		tmp = remain;
		remain = ft_strjoin(tmp, buf);
		free(tmp);
		if (!remain)
		{
			free(buf);
			return (NULL);
		}
	}
	free(buf);
	return (remain);
}

static char	*reading_file(char *remain, int fd)
{
	ssize_t	n;
	char	*buf;

	n = 1;
	buf = malloc(sizeof(char) * (BUFFER_SIZE + 1));
	if (!buf)
	{
		free(remain);
		remain = NULL;
		return (NULL);
	}
	return (loop_read(remain, fd, n, buf));
}

static char	*beginning(char *remain, int fd)
{
	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	remain = reading_file(remain, fd);
	return (remain);
}

char	*get_next_line(int fd)
{
	char		*res;
	static char	*remain;

	remain = beginning(remain, fd);
	if (!remain)
		return (NULL);
	if (remain[0] == '\0')
	{
		free(remain);
		remain = NULL;
		return (NULL);
	}
	if (verif_char(remain) == 0)
	{
		res = remain;
		remain = NULL;
		return (res);
	}
	res = pars_string(remain);
	if (!res)
	{
		free(remain);
		remain = NULL;
	}
	return (res);
}
