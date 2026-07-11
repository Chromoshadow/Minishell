/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_subnstr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/12 15:34:43 by mlaurent          #+#    #+#             */
/*   Updated: 2025/04/17 16:22:58 by mlaurent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_subnstr(char const *s, unsigned int start, size_t n)
{
	unsigned int	i;
	char			*substr;

	i = 0;
	if (ft_strlen(s) <= start)
		n = 0;
	else if (n > ft_strlen(s + start))
		n = ft_strlen(s + start);
	substr = malloc(sizeof(char) * (n) + 1);
	if (substr == NULL)
		return (0);
	while (i + start < ft_strlen(s) != '\0' && i < n)
	{
		substr[i] = s[i + start];
		i++;
	}
	substr[i] = '\0';
	return (substr);
}
