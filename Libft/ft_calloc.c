/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_calloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/12 14:50:24 by mlaurent          #+#    #+#             */
/*   Updated: 2025/01/10 15:37:23 by mlaurent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_calloc(size_t nmemb, size_t size)
{
	void	*array;
	size_t	total_size;
	size_t	i;

	total_size = nmemb * size;
	if (nmemb != 0 && total_size / nmemb != size)
		return (NULL);
	array = malloc(total_size);
	if (array == NULL)
		return (NULL);
	i = 0;
	while (i < total_size)
	{
		((unsigned char *)array)[i] = '\0';
		i++;
	}
	return (array);
}
