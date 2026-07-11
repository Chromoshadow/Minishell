/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokens.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 17:48:22 by mlaurent          #+#    #+#             */
/*   Updated: 2025/05/14 17:49:46 by mlaurent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_count_tokens(const char *s)
{
	int		i;
	int		count;
	char	quote;

	i = 0;
	count = 0;
	while (s[i])
	{
		while (s[i] == ' ')
			i++;
		if (!s[i])
			break ;
		quote = 0;
		while (s[i] && (quote || s[i] != '|'))
		{
			quote = ft_update_quote(quote, s[i]);
			i++;
		}
		if (quote != 0)
			return (-1);
		count++;
		if (s[i] == '|')
			i++;
	}
	return (count);
}

char	*ft_copy_token(const char *start, int len)
{
	while (len > 0 && *start == ' ')
	{
		start++;
		len--;
	}
	while (len > 0 && start[len - 1] == ' ')
		len--;
	return (ft_strndup(start, len));
}

void	ft_free_tokens(char **tokens, int n)
{
	int	i;

	i = 0;
	while (i < n)
		free(tokens[i++]);
	free(tokens);
}

const char	*ft_next_token(const char *s, char **tok)
{
	const char	*start;
	char		quote;

	start = s;
	quote = 0;
	while (*s && (quote || *s != '|'))
	{
		quote = ft_update_quote(quote, *s);
		s++;
	}
	if (quote != 0)
		return (NULL);
	if (s > start)
	{
		*tok = ft_copy_token(start, s - start);
		if (!*tok)
			return (NULL);
	}
	else
		*tok = NULL;
	if (*s == '|')
		s++;
	return (s);
}
