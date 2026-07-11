/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putnbr_hex_maj.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/10 14:52:56 by mlaurent          #+#    #+#             */
/*   Updated: 2025/01/10 15:08:20 by mlaurent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

size_t	ft_putnbr_hex_maj(const unsigned int nb)
{
	if (nb / 16 != 0)
		return (ft_putnbr_hex_maj(nb / 16) + ft_putnbr_hex_maj(nb % 16));
	else if (nb / 10 == 0)
		ft_putchar(nb + '0');
	else
		ft_putchar((char)nb - 10 + 'A');
	return (1);
}
