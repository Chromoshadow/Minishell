/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   environment_variables1.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/02 15:08:55 by mlaurent          #+#    #+#             */
/*   Updated: 2025/05/12 12:58:31 by mlaurent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

bool	expandable_variable(char *cmd)
{
	int		i;
	bool	s_quotes;
	bool	d_quotes;

	i = 0;
	s_quotes = false;
	d_quotes = false;
	if (!cmd)
		return (false);
	while (cmd[i])
	{
		if (cmd[i] == '\'' && !d_quotes)
			s_quotes = !s_quotes;
		else if (cmd[i] == '"' && !s_quotes)
			d_quotes = !d_quotes;
		else if (cmd[i] == '$' && !s_quotes)
		{
			if (cmd[i + 1] && (cmd[i + 1] == '?' || cmd[i + 1] == '_'
					|| ft_isalpha(cmd[i + 1])))
				return (true);
		}
		i++;
	}
	return (false);
}

void	init_expander(t_env *env, t_expander *expander)
{
	expander->i = 0;
	expander->j = 0;
	expander->size = 0;
	expander->exit_status = env->exit_status;
	expander->s_quotes = false;
	expander->d_quotes = false;
}

void	count_s_quotes(t_expander *expander)
{
	expander->s_quotes = !expander->s_quotes;
	expander->i++;
}

void	count_d_quotes(t_expander *expander)
{
	expander->d_quotes = !expander->d_quotes;
	expander->i++;
}

void	handle_question_mark(t_expander *expander)
{
	char	*tmp;

	tmp = ft_itoa(expander->exit_status);
	if (tmp)
	{
		expander->size += ft_strlen(tmp);
		free(tmp);
	}
	expander->i++;
}
