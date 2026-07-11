/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   split_pipes.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/02 15:21:08 by mlaurent          #+#    #+#             */
/*   Updated: 2025/05/14 17:53:06 by mlaurent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	ft_update_quote(char quote, char c)
{
	if ((c == '\'' || c == '"') && (quote == 0 || quote == c))
	{
		if (quote == 0)
			return (c);
		else
			return (0);
	}
	return (quote);
}

void	skip_spaces(const char *s, size_t *i)
{
	while (s[*i] && ft_isspace((unsigned char)s[*i]))
		(*i)++;
}

void	init_piper(t_piper *piper, const char *s)
{
	piper->count = ft_count_tokens(s);
	piper->tokens = malloc(sizeof(char *) * (piper->count + 1));
}

char	**ft_split_pipe(const char *s)
{
	t_piper	piper;
	int		i;

	init_piper(&piper, s);
	if (piper.count == -1 || !piper.tokens)
		return (NULL);
	i = 0;
	while (*s)
	{
		while (*s == ' ')
			s++;
		s = ft_next_token(s, &piper.tok);
		if (!s)
		{
			ft_free_tokens(piper.tokens, i);
			return (NULL);
		}
		if (piper.tok)
			piper.tokens[i++] = piper.tok;
	}
	piper.tokens[i] = NULL;
	return (piper.tokens);
}
