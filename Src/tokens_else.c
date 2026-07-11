/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokens_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 17:43:45 by mlaurent          #+#    #+#             */
/*   Updated: 2025/05/14 17:44:47 by mlaurent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	is_token_delim(char c)
{
	return (ft_isspace((unsigned char)c) || is_meta_start(c));
}

size_t	count_cmds_tokens(const char *s)
{
	size_t	i;
	size_t	c;

	i = 0;
	c = 0;
	while (s[i])
	{
		skip_spaces(s, &i);
		if (!s[i])
			break ;
		c++;
		if (is_meta_start(s[i]))
			i += meta_len(&s[i]);
		else
			while (s[i] && !is_token_delim(s[i]))
				i++;
	}
	return (c);
}

char	*next_token(const char *s, size_t *i)
{
	size_t	start;

	start = *i;
	while (s[*i] && !is_token_delim(s[*i]))
	{
		if (s[*i] == '"' || s[*i] == '\'')
			*i = scan_quoted(s, *i);
		else
			(*i)++;
	}
	return (substr_dup(&s[start], *i - start));
}
