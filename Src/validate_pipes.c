/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_pipes.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/02 15:02:41 by mlaurent          #+#    #+#             */
/*   Updated: 2025/05/15 16:41:06 by mlaurent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

bool	ends_with_pipe(const char *line)
{
	int		i;
	char	quote;

	i = (int)ft_strlen(line) - 1;
	quote = 0;
	while (i >= 0)
	{
		quote = ft_update_quote(quote, line[i]);
		if (!ft_isspace(line[i]))
			break ;
		i--;
	}
	return (i >= 0 && line[i] == '|' && quote == 0);
}

bool	has_consecutive_pipes(const char *line)
{
	int		i;
	char	quote;

	i = 0;
	quote = 0;
	while (line[i])
	{
		quote = ft_update_quote(quote, line[i]);
		if (line[i] == '|' && quote == 0)
		{
			i++;
			while (line[i] && ft_isspace(line[i]))
				i++;
			if (line[i] == '|' || line[i] == '\0')
				return (true);
		}
		else
			i++;
	}
	return (false);
}

bool	is_starting_with_pipe(const char *line)
{
	int	i;

	i = 0;
	while (line[i] && ft_isspace(line[i]))
		i++;
	return (line[i] == '|');
}

bool	is_invalid_pipe_syntax(t_env *env)
{
	const char	*line = env->line;

	if (is_starting_with_pipe(line))
		return (true);
	if (has_consecutive_pipes(line))
		return (true);
	if (ends_with_pipe(line))
		return (true);
	return (false);
}
