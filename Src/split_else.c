/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   split_else.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/02 15:17:22 by mlaurent          #+#    #+#             */
/*   Updated: 2025/05/14 17:45:02 by mlaurent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	**ft_split_else(const char *src)
{
	char	**res;
	size_t	cnt;
	size_t	i;
	size_t	t;

	if (!src)
		return (NULL);
	cnt = count_cmds_tokens(src);
	res = malloc((cnt + 1) * sizeof(*res));
	if (!res)
		return (NULL);
	i = 0;
	t = 0;
	while (src[i])
	{
		skip_spaces(src, &i);
		if (!src[i])
			break ;
		if (is_meta_start(src[i]))
			res[t++] = next_meta(src, &i);
		else
			res[t++] = next_token(src, &i);
	}
	res[t] = NULL;
	return (res);
}

size_t	scan_quoted(const char *s, size_t pos)
{
	char	qc;

	qc = s[pos++];
	while (s[pos] && s[pos] != qc)
		pos++;
	if (s[pos] == qc)
		pos++;
	return (pos);
}

char	*next_meta(const char *s, size_t *i)
{
	int		len;
	char	*tok;

	len = meta_len(&s[*i]);
	tok = substr_dup(&s[*i], len);
	*i += len;
	return (tok);
}

char	*substr_dup(const char *s, size_t len)
{
	char	*p;

	p = malloc(len + 1);
	if (!p)
		return (NULL);
	ft_memcpy(p, s, len);
	p[len] = '\0';
	return (p);
}
