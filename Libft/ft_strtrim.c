/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strtrim.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hdyani <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 14:31:43 by hdyani            #+#    #+#             */
/*   Updated: 2025/10/25 11:47:38 by hdyani           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static	int	ft_inset(char c, char const *set)
{
	int	i;

	i = 0;
	while (set[i])
	{
		if (set[i] == c)
			return (1);
		i++;
	}
	return (0);
}

static size_t	count_len_trimmed(char const *str, char const *set)
{
	size_t	i;
	size_t	j;
	size_t	len;
	size_t	size;

	len = ft_strlen(str);
	if (len == 0)
		return (0);
	i = 0;
	while (str[i] && ft_inset(str[i], set))
		i++;
	if (i == len)
		return (0);
	j = len - 1;
	while (j > i && ft_inset(str[j], set))
		j--;
	size = (j - i + 1);
	return (size);
}

char	*ft_strtrim(char const *s1, char const *set)
{
	size_t	i;
	size_t	j;
	size_t	trimmed_size;
	char	*trimmed;

	if (!s1 || !set)
		return (NULL);
	i = 0;
	trimmed_size = count_len_trimmed(s1, set);
	if (trimmed_size == 0)
		return (ft_strdup(""));
	trimmed = malloc(sizeof(char) * trimmed_size + 1);
	if (!trimmed)
		return (NULL);
	while (ft_inset(s1[i], set) && s1[i])
		i++;
	j = 0;
	while (j < trimmed_size)
		trimmed[j++] = s1[i++];
	trimmed[j] = 0;
	return (trimmed);
}
