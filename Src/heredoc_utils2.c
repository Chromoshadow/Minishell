/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_utils2.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/16 20:51:31 by xupan             #+#    #+#             */
/*   Updated: 2025/05/17 14:17:49 by mlaurent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*expand_heredoc_variables(char *line, t_env *env)
{
	t_expander	expander;
	char		*result;

	if (!line || !ft_strchr(line, '$'))
		return (line);
	init_expander(env, &expander);
	if (calculate_expansion(env, line, &expander))
	{
		free(expander.tmp);
		return (line);
	}
	make_expansion(env, line, &expander);
	result = expander.expanded;
	free(line);
	return (result);
}

bool	is_delimiter_quoted(char *str)
{
	if (!str || !*str)
		return (false);
	return (ft_strchr(str, '\'') != NULL || ft_strchr(str, '"') != NULL);
}

char	*clean_delimiter(char *delimiter)
{
	char	*cleaned;

	if (!delimiter)
		return (NULL);
	cleaned = remove_quotes(ft_strdup(delimiter));
	return (cleaned);
}
