/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: castro <castro@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/21 18:17:13 by castro            #+#    #+#             */
/*   Updated: 2026/11/21 18:38:15 by castro           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t	ft_strlen(const char *s)
{
	size_t	i;

	i = 0;
	while (s[i])
		i++;
	return (i);
}

char	*ft_strchr(const char *s, int c)
{
	size_t	i;

	i = 0;
	if (!s)
		return (NULL);
	while (s[i] && s[i] != (unsigned char)c)
	{
		i++;
	}
	if (s[i] == (unsigned char)c)
		return ((char *)&s[i]);
	else
		return (NULL);
}

char	*ft_strjoin(char const *s1, char const *s2)
{
	char	*arr;
	size_t	len1;
	size_t	len2;
	size_t	i;

	len1 = ft_strlen(s1);
	len2 = ft_strlen(s2);
	arr = malloc(sizeof(char) * (len1 + len2 + 1));
	if (arr == NULL)
		return (NULL);
	i = 0;
	while (i < len1)
	{
		arr[i] = s1[i];
		i++;
	}
	while (i < (len1 + len2))
	{
		arr[i] = s2[i - len1];
		i++;
	}
	arr[i] = '\0';
	return (arr);
}

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	size_t	len_s;
	char	*arr;
	size_t	len_sub;

	len_sub = 0;
	len_s = ft_strlen(s);
	if (start >= len_s)
	{
		arr = malloc(sizeof(char));
		if (arr == NULL)
			return (NULL);
		arr[0] = '\0';
		return (arr);
	}
	if (len < (len_s - start))
		len_sub = len;
	else
	{
		len_sub = len_s - start;
	}
	arr = malloc(sizeof(char) * (len_sub + 1));
	if (arr == NULL)
		return (NULL);
	ft_strlcpy(arr, (s + start), len_sub + 1);
	return (arr);
}
