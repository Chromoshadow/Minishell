/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   make_commands.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xupan <xupan@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/02 15:29:47 by mlaurent          #+#    #+#             */
/*   Updated: 2025/05/17 16:37:12 by xupan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	append_arg(t_command *cmd, char *arg, int *j)
{
	cmd->argv[*j] = ft_strdup(arg);
	if (!cmd->argv[*j])
		return (1);
	(*j)++;
	return (0);
}

int	parse_token(t_command *cmd, char **all, t_env *env)
{
	int				i;
	int				j;
	t_redirect_data	data;

	i = 0;
	j = 0;
	malloc_cmd(cmd, all);
	data.env = env;
	data.j = &j;
	while (all[i])
	{
		if (handle_redirection(cmd, all, &i, &data))
			return (1);
	}
	cmd->argv[j] = NULL;
	return (0);
}

int	process_heredocs_first(t_command *cmd, char **all, t_env *env)
{
	int	i;
	int	heredoc_error;

	i = 0;
	heredoc_error = 0;
	while (all[i])
	{
		if (ft_strcmp(all[i], "<<") == 0)
		{
			if (!all[i + 1] || is_metachar(all[i + 1]))
			{
				ft_putendl_fd("syntax error near unexpected token `newline'",
					2);
				return (1);
			}
			if (handle_heredoc(cmd, all, i + 1, env))
			{
				heredoc_error = 1;
				break ;
			}
		}
		i++;
	}
	return (heredoc_error);
}

int	process_single_cmd(t_env *env, int i)
{
	char	**all;
	int		parse_error;
	int		heredoc_error;

	parse_error = 0;
	init_cmds(&env->cmds[i]);
	all = ft_split_else(env->tokens[i]);
	if (!all)
		return (-1);
	environ_variable(env, &all);
	heredoc_error = process_heredocs_first(&env->cmds[i], all, env);
	if (heredoc_error)
	{
		env->cmds[i].invalid_cmd = 1;
		parse_error = 1;
	}
	else if (parse_token(&env->cmds[i], all, env))
	{
		env->cmds[i].invalid_cmd = 1;
		parse_error = 1;
	}
	cleanup_empty_argv(&env->cmds[i]);
	ft_free_split_1(all);
	return (parse_error);
}

int	make_cmds(t_env *env)
{
	int	i;
	int	error;
	int	result;

	i = 0;
	error = 0;
	while (i < env->nb_cmds)
	{
		result = process_single_cmd(env, i);
		if (result == -1)
			return (0);
		else if (result == 1)
			error = 1;
		i++;
	}
	return (error);
}
