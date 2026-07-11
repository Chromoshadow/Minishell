/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strnjoin.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/28 16:34:13 by mlaurent          #+#    #+#             */
/*   Updated: 2025/04/28 16:37:21 by mlaurent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strnjoin(int count, ...)
{
	va_list	args;
	char	*result;
	char	*temp;
	int		i;

	va_start(args, count);
	result = ft_strdup("");
	if (!result)
		return (NULL);
	i = 0;
	while (i < count)
	{
		temp = ft_strjoin(result, va_arg(args, char *));
		free(result);
		if (!temp)
		{
			va_end(args);
			return (NULL);
		}
		result = temp;
		i++;
	}
	va_end(args);
	return (result);
}
