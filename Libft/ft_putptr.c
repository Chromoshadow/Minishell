/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putptr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/10 14:57:40 by mlaurent          #+#    #+#             */
/*   Updated: 2025/01/10 15:08:08 by mlaurent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_putptr(void *ptr)
{
	int			i;
	int			sum;
	int			digits[16];
	uintptr_t	address;

	address = (uintptr_t)ptr;
	i = 0;
	sum = 0;
	if (address == 0)
	{
		sum += write(1, "(nil)", 5);
		return (sum);
	}
	while (address > 0)
	{
		digits[i] = address % 16;
		address /= 16;
		i++;
	}
	sum += write(1, "0x", 2);
	while (i--)
		sum += ft_putchar("0123456789abcdef"[digits[i]]);
	return (sum);
}
