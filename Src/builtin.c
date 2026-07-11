/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 19:05:06 by mlaurent          #+#    #+#             */
/*   Updated: 2025/05/13 16:00:37 by mlaurent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	is_builtin(char *cmd)
{
	return (!ft_strcmp(cmd, "cd") || !ft_strcmp(cmd, "echo") || !ft_strcmp(cmd,
			"pwd") || !ft_strcmp(cmd, "export") || !ft_strcmp(cmd, "unset")
		|| !ft_strcmp(cmd, "env") || !ft_strcmp(cmd, "exit"));
}

void	init_exit(t_env *env, t_executor *executor, char **args)
{
	if (env->nb_cmds == 1)
	{
		cleanup_executor(executor);
		ft_exit(env, args);
	}
	else if (env->nb_cmds > 1)
	{
		cleanup_executor(executor);
		ft_exit2(args);
	}
}

int	exec_builtin(t_env *env, t_executor *executor, char **args)
{
	if (!args[0])
		return (1);
	if (!ft_strcmp(args[0], "cd"))
		return (builtin_cd(env, args));
	else if (!ft_strcmp(args[0], "echo"))
		return (builtin_echo(args));
	else if (!ft_strcmp(args[0], "pwd"))
		return (builtin_pwd());
	else if (!ft_strcmp(args[0], "export"))
		return (builtin_export(args, &env->env_list));
	else if (!ft_strcmp(args[0], "unset"))
	{
		builtin_unset(args, &env->env_list);
		return (0);
	}
	else if (!ft_strcmp(args[0], "env"))
	{
		builtin_env(env->env_list);
		return (0);
	}
	else if (!ft_strcmp(args[0], "exit"))
		init_exit(env, executor, args);
	return (1);
}
