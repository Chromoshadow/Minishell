/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   environment_variables2.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xupan <xupan@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/02 17:07:59 by xupan             #+#    #+#             */
/*   Updated: 2025/05/16 16:28:21 by xupan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	extract_variable_name(const char *cmd, t_expander *expander)
{
	expander->start = expander->i;
	expander->end = 0;
	if (cmd[expander->i] && (cmd[expander->i] == '_'
			|| ft_isalpha(cmd[expander->i])))
	{
		expander->end++;
		expander->i++;
		while (cmd[expander->i] && (cmd[expander->i] == '_'
				|| ft_isalnum(cmd[expander->i])))
		{
			expander->end++;
			expander->i++;
		}
	}
	expander->tmp = ft_subnstr(cmd, expander->start, expander->end);
	if (!expander->tmp)
	{
		ft_putstr_fd("error variable name", 2);
		return (1);
	}
	return (0);
}

void	update_size_from_env(t_env *env, t_expander *expander)
{
	char	*value;

	value = ft_getenv(env->env_list, expander->tmp);
	if (value)
		expander->size += ft_strlen(value);
	free(expander->tmp);
}

int	count_variable(t_env *env, const char *cmd, t_expander *expander)
{
	if (cmd[expander->i] == '?')
		handle_question_mark(expander);
	else if (cmd[expander->i] && (cmd[expander->i] == '_'
			|| ft_isalpha(cmd[expander->i])))
	{
		if (extract_variable_name(cmd, expander))
			return (1);
		update_size_from_env(env, expander);
	}
	else
		expander->size++;
	return (0);
}

int	calculate_expansion(t_env *env, const char *cmd, t_expander *expander)
{
	while (cmd[expander->i])
	{
		if (cmd[expander->i] == '\'' && !expander->d_quotes)
			count_s_quotes(expander);
		else if (cmd[expander->i] == '"' && !expander->s_quotes)
			count_d_quotes(expander);
		else if (cmd[expander->i] == '$' && !expander->s_quotes)
		{
			expander->i++;
			if (count_variable(env, cmd, expander))
				return (1);
		}
		else
		{
			expander->i++;
			expander->size++;
		}
	}
	expander->size++;
	return (0);
}

void	expand_s_quotes(t_expander *expander)
{
	expander->s_quotes = !expander->s_quotes;
	expander->i++;
}
