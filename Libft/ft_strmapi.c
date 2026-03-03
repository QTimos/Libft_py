/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strmapi.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hdyani <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/16 17:49:20 by hdyani            #+#    #+#             */
/*   Updated: 2025/10/17 09:54:45 by hdyani           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strmapi(char const *s, char (*f)(unsigned int, char))
{
	char	*mapped;
	size_t	i;
	size_t	s_len;

	if (!s || !f)
		return (NULL);
	s_len = ft_strlen(s);
	mapped = malloc(sizeof(char) * (s_len + 1));
	if (!mapped)
		return (NULL);
	i = 0;
	while (i < s_len)
	{
		mapped[i] = f(i, s[i]);
		i++;
	}
	mapped[s_len] = 0;
	return (mapped);
}
