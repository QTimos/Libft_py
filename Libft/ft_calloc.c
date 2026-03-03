/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_calloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hdyani <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 12:05:57 by hdyani            #+#    #+#             */
/*   Updated: 2025/10/24 08:45:32 by hdyani           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_calloc(size_t nmemb, size_t size)
{
	size_t			total_size;
	unsigned char	*arr;

	if (size != 0 && nmemb > (size_t)-1 / size)
		return (NULL);
	total_size = size * nmemb;
	arr = (unsigned char *)malloc(total_size);
	if (!arr)
		return (NULL);
	ft_bzero(arr, (total_size));
	return ((void *)arr);
}
