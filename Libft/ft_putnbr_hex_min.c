/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putnbr_hex_min.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/10 14:55:44 by mlaurent          #+#    #+#             */
/*   Updated: 2025/01/10 15:08:15 by mlaurent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

size_t	ft_putnbr_hex_min(const unsigned int nb)
{
	if (nb / 16 != 0)
		return (ft_putnbr_hex_min(nb / 16) + ft_putnbr_hex_min(nb % 16));
	else if (nb / 10 == 0)
		ft_putchar(nb + '0');
	else
		ft_putchar((char)nb - 10 + 'a');
	return (1);
}
