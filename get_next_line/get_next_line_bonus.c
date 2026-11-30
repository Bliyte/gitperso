/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clrenaul <clrenaul@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 14:42:59 by clrenaul          #+#    #+#             */
/*   Updated: 2026/11/27 15:25:46 by clrenaul         ###   ########.fr       */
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

static char	*free_remain(char **remain)
{
	free(*remain);
	*remain = NULL;
	return (NULL);
}

char	*get_next_line(int fd)
{
	char		*res;
	static char	*remain[1024];

	if (fd < 0 || fd >= 1024 || BUFFER_SIZE <= 0)
		return (NULL);
	remain[fd] = reading_file(remain[fd], fd);
	if (!remain[fd])
		return (NULL);
	if (remain[fd][0] == '\0')
		return (free_remain(&remain[fd]));
	if (verif_char(remain[fd]) == 0)
	{
		res = remain[fd];
		remain[fd] = NULL;
		return (res);
	}
	res = pars_string(remain[fd]);
	if (!res || remain[fd][0] == '\0')
	{
		free(remain[fd]);
		remain[fd] = NULL;
	}
	return (res);
}
