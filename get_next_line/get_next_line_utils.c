/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clrenaul <clrenaul@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 14:48:28 by clrenaul          #+#    #+#             */
/*   Updated: 2026/11/26 17:27:18 by clrenaul         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>

size_t	ft_strlen(const char *s)
{
	size_t	i;

	i = 0;
	if (!s)
		return (0);
	while (s[i])
		i++;
	return (i);
}

int	verif_char(char	*str)
{
	int	i;

	i = 0;
	if (str == NULL)
		return (0);
	if (str[0] == '\n')
		return (1);
	while (str[i])
	{
		if (str[i] == '\n')
			return (i);
		i++;
	}
	return (0);
}

char	*ft_strcpy(char *dest, char *src)
{
	int	i;

	i = 0;
	while (src[i])
	{
		dest[i] = src[i];
		i++;
	}
	dest[i] = '\0';
	return (dest);
}

char	*ft_strjoin(char const *s1, char const *s2)
{
	char	*res;
	int		i;
	int		j;

	i = 0;
	j = 0;
	res = malloc(sizeof(char) * ((ft_strlen(s1) + ft_strlen(s2)) + 1));
	if (!res)
		return (NULL);
	while (s1 != NULL && s1[i])
	{
		res[i] = s1[i];
		i++;
	}
	while (s2[j])
	{
		res[i + j] = s2[j];
		j++;
	}
	res[i + j] = '\0';
	return (res);
}

char	*pars_string(char *remain)
{
	int		i;
	int		j;
	char	*res;

	i = 0;
	j = 0;
	if (!verif_char(remain))
		return (NULL);
	res = malloc(sizeof(char) * (verif_char(remain) + 2));
	if (!res)
		return (NULL);
	while (remain[i] != '\n')
	{
		res[i] = remain[i];
		i++;
	}
	res[i] = '\n';
	res[i + 1] = '\0';
	remain = ft_strcpy(remain, remain + (i + 1));
	return (res);
}
