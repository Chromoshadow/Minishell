/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putnbr_base.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/10 16:55:53 by mlaurent          #+#    #+#             */
/*   Updated: 2025/01/10 16:58:56 by mlaurent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static bool	ft_test_base(char *base)
{
	int	i;
	int	j;

	i = 0;
	if (ft_strlen(base) <= 1)
		return (false);
	while (base[i] != '\0')
	{
		if (base[i] == '+' || base[i] == '-')
			return (false);
		i++;
	}
	i = 0;
	while (base[i] != '\0')
	{
		j = i + 1;
		while (base[j] != '\0')
		{
			if (base[i] == base[j])
				return (false);
			j++;
		}
		i++;
	}
	return (true);
}

void	ft_putnbr_base(int nbr, char *base)
{
	int		i;
	long	bignbr;
	int		digits[33];

	i = 0;
	bignbr = nbr;
	if (ft_test_base(base) == false)
		return ;
	if (bignbr < 0)
	{
		ft_putchar('-');
		bignbr = -bignbr;
	}
	if (bignbr == 0)
		ft_putchar(base[0]);
	while (bignbr > 0)
	{
		digits[i] = bignbr % ft_strlen(base);
		bignbr /= ft_strlen(base);
		i++;
	}
	while (i-- > 0)
	{
		ft_putchar(base[digits[i]]);
	}
}
