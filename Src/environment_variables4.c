/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   environment_variables4.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/02 17:16:14 by xupan             #+#    #+#             */
/*   Updated: 2026/12/03 13:24:58 by mlaurent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	has_env_var(char *cmd)
{
	int		i;
	bool	s_quotes;
	bool	d_quotes;

	i = 0;
	s_quotes = false;
	d_quotes = false;
	if (!cmd)
		return (0);
	while (cmd[i])
	{
		if (cmd[i] == '\'' && !d_quotes)
			s_quotes = !s_quotes;
		else if (cmd[i] == '"' && !s_quotes)
			d_quotes = !d_quotes;
		else if (cmd[i] == '$' && !s_quotes)
			return (1);
		i++;
	}
	return (0);
}

char	*expand_variable(t_env *env, char *cmd)
{
	t_expander	expander;
	char		*result;
	// int			had_env_var;

	// had_env_var = has_env_var(cmd);
	init_expander(env, &expander);
	if (calculate_expansion(env, cmd, &expander))
	{
		free(expander.tmp);
		return (NULL);
	}
	make_expansion(env, cmd, &expander);
	result = expander.expanded;
	free(cmd);
	return (result);
}

void	process_cmd_position(t_env *env, char ***all, int i)
{
	char	*expanded;
	char	*original;

	original = ft_strdup((*all)[i]);
	expanded = expand_variable(env, (*all)[i]);
	if (!expanded || expanded[0] == '\0')
	{
		free(expanded);
		free(original);
		(*all)[i] = ft_strdup("__ENV_EMPTY__");
	}
	else
	{
		(*all)[i] = expanded;
		free(original);
	}
}

void	environ_variable(t_env *env, char ***all)
{
	int		i;
	bool	is_cmd_pos;

	i = 0;
	while ((*all)[i])
	{
		if (i > 0 && ft_strcmp((*all)[i - 1], "<<") == 0)
		{
			i++;
			continue ;
		}
		is_cmd_pos = (i == 0 || (i > 0 && is_metachar((*all)[i - 1])));
		if (expandable_variable((*all)[i]))
		{
			if (is_cmd_pos && has_env_var((*all)[i]))
				process_cmd_position(env, all, i);
			else
				(*all)[i] = expand_variable(env, (*all)[i]);
		}
		else
			remove_useless_quotes(all, i);
		i++;
	}
}
