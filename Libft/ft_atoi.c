/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hdyani <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 11:47:50 by hdyani            #+#    #+#             */
/*   Updated: 2025/10/25 13:14:36 by hdyani           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static	int	ft_isspace(char c)
{
	return ((c >= 9 && c <= 13) || c == ' ');
}

static	void	ft_handle_sign(const char *nptr, int *i, int *sign)
{
	if (nptr[*i] == '-')
		*sign = -(*sign);
	(*i)++;
}

int	ft_atoi(const char *nptr)
{
	int		i;
	int		sign;
	long	atoi;
	long	prev;

	i = 0;
	atoi = 0;
	sign = 1;
	while (ft_isspace(nptr[i]))
		i++;
	if (nptr[i] == '-' || nptr[i] == '+')
		ft_handle_sign(nptr, &i, &sign);
	while (nptr[i] >= '0' && nptr[i] <= '9')
	{
		prev = atoi;
		atoi = (atoi * 10) + (nptr[i] - '0');
		if (atoi < prev && sign == 1)
			return (-1);
		else if (atoi < prev && sign == -1)
			return (0);
		i++;
	}
	return ((int)(atoi * sign));
}
