/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memmove.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hdyani <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 11:36:32 by hdyani            #+#    #+#             */
/*   Updated: 2025/10/14 15:20:43 by hdyani           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memmove(void *dest, const void *src, size_t n)
{
	size_t			i;
	unsigned char	*srcp;
	unsigned char	*destp;

	i = 0;
	srcp = (unsigned char *)src;
	destp = (unsigned char *)dest;
	if (dest == src || n == 0)
		return (dest);
	if (destp > srcp)
	{
		i = n;
		while (i-- > 0)
			destp[i] = srcp[i];
	}
	else
	{
		while (i < n)
		{
			destp[i] = srcp[i];
			i++;
		}
	}
	return (dest);
}
