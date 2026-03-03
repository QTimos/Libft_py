/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hdyani <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/16 10:46:40 by hdyani            #+#    #+#             */
/*   Updated: 2025/10/21 10:46:29 by hdyani           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static	int	ft_count_chars(int n)
{
	int		count;
	long	num;

	count = 0;
	num = n;
	if (num <= 0)
	{
		num = -num;
		count++;
	}
	while (num > 0)
	{
		num = num / 10;
		count++;
	}
	return (count);
}

char	*ft_itoa(int n)
{
	int		char_count;
	long	num;
	char	*ascii;

	char_count = ft_count_chars(n);
	ascii = malloc(sizeof(char) * (char_count + 1));
	if (!ascii)
		return (NULL);
	ascii[char_count] = 0;
	num = n;
	if (num < 0)
	{
		ascii[0] = '-';
		num = -num;
	}
	if (num == 0)
		ascii[0] = '0';
	while (num > 0)
	{
		char_count--;
		ascii[char_count] = (num % 10) + '0';
		num /= 10;
	}
	return (ascii);
}
