/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   environment_variables3.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xupan <xupan@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/02 17:08:34 by xupan             #+#    #+#             */
/*   Updated: 2025/05/16 16:38:45 by xupan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	join_string(t_env *env, const char *cmd, t_expander *expander)
{
	char	*value;
	size_t	len;

	expander->start = expander->i;
	expander->end = 0;
	extract_var_name(cmd, expander);
	expander->tmp = ft_subnstr(cmd, expander->start, expander->end);
	if (!expander->tmp)
		perror("join_string: ft_subnstr failed");
	value = ft_getenv(env->env_list, expander->tmp);
	free(expander->tmp);
	if (value)
	{
		len = ft_strlen(value);
		ft_memcpy(expander->expanded + expander->j, value, len);
		expander->j += len;
	}
}

void	join_variables(t_env *env, const char *cmd, t_expander *expander)
{
	expander->i++;
	if (cmd[expander->i] == '?')
		join_exit_status(expander);
	else if (cmd[expander->i] == '_' || ft_isalpha(cmd[expander->i]))
		join_string(env, cmd, expander);
	else
		expander->expanded[expander->j++] = '$';
}

void	make_expansion(t_env *env, const char *cmd, t_expander *expander)
{
	expander->expanded = ft_calloc(1, expander->size + 1);
	init_expander(env, expander);
	while (cmd[expander->i])
	{
		if (cmd[expander->i] == '\'' && !expander->d_quotes)
			expand_s_quotes(expander);
		else if (cmd[expander->i] == '"' && !expander->s_quotes)
			expand_d_quotes(expander);
		else if (cmd[expander->i] == '$' && !expander->s_quotes)
			join_variables(env, cmd, expander);
		else
			expander->expanded[expander->j++] = cmd[expander->i++];
	}
	expander->expanded[expander->j] = '\0';
}
