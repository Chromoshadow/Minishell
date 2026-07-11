/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putnbr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/10 14:45:15 by mlaurent          #+#    #+#             */
/*   Updated: 2025/01/10 15:07:54 by mlaurent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_putnbr(int nb)
{
	int		i;
	int		sum;
	long	l;
	char	digits[11];

	i = 0;
	l = nb;
	sum = 0;
	if (l < 0)
	{
		sum += write(1, "-", 1);
		l = -l;
	}
	if (l == 0)
		return (write(1, "0", 1));
	while (l > 0)
	{
		digits[i] = l % 10 + '0';
		l /= 10;
		i++;
	}
	sum += i;
	while (i--)
		write(1, &digits[i], 1);
	return (sum);
}
