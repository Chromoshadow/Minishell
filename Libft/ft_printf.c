/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/10 14:25:53 by mlaurent          #+#    #+#             */
/*   Updated: 2025/01/10 15:08:35 by mlaurent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	ft_char_in_set(char c)
{
	int		i;
	char	*set;

	i = 0;
	set = "cspdiuxX%";
	while (set[i] != '\0')
	{
		if (c == set[i])
		{
			return (1);
		}
		i++;
	}
	return (0);
}

static int	ft_select_format(va_list arguments, const char c)
{
	int	sum;

	sum = 0;
	if (c == 'c')
		sum += ft_putchar(va_arg(arguments, int));
	else if (c == 's')
		sum += ft_putstr(va_arg(arguments, char *));
	else if (c == 'p')
		sum += ft_putptr(va_arg(arguments, void *));
	else if (c == 'i' || c == 'd')
		sum += ft_putnbr(va_arg(arguments, int));
	else if (c == 'u')
		sum += ft_putuint(va_arg(arguments, size_t));
	else if (c == 'x')
		sum += ft_putnbr_hex_min(va_arg(arguments, int));
	else if (c == 'X')
		sum += ft_putnbr_hex_maj(va_arg(arguments, int));
	else if (c == '%')
		sum += ft_putchar('%');
	return (sum);
}

int	ft_printf(const char *format, ...)
{
	va_list	arguments;
	int		sum;
	int		i;

	i = 0;
	sum = 0;
	if (format == NULL)
		return (-1);
	va_start(arguments, format);
	while (format[i] != '\0')
	{
		if (format[i] == '%' && ft_char_in_set(format[i + 1]) == 1)
		{
			sum += ft_select_format(arguments, format[i + 1]);
			i++;
		}
		else
			sum += ft_putchar(format[i]);
		i++;
	}
	va_end(arguments);
	return (sum);
}
