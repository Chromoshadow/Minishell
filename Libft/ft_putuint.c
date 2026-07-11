/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putuint.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/10 15:06:51 by mlaurent          #+#    #+#             */
/*   Updated: 2025/01/10 15:07:48 by mlaurent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_putuint(unsigned int nb)
{
	char	digits[20];
	int		i;
	long	l;
	int		sum;

	i = 0;
	l = nb;
	if (l == 0)
		return (write(1, "0", 1));
	while (l > 0)
	{
		digits[i] = l % 10 + '0';
		l /= 10;
		i++;
	}
	sum = i;
	while (i--)
		write(1, &digits[i], 1);
	return (sum);
}
