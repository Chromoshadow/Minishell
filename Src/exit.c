/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/02 15:24:35 by mlaurent          #+#    #+#             */
/*   Updated: 2025/05/13 16:44:59 by mlaurent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	error_exit(t_env *env, char *str)
{
	error_next_line(env, str);
	free_env_list(env->env_list);
	rl_clear_history();
	exit(EXIT_FAILURE);
}

void	exit_clear_minishell(t_env *env)
{
	int	i;

	i = 0;
	if (env->line)
		free(env->line);
	if (env->tokens)
		ft_free_split_1(env->tokens);
	if (env->cmds)
	{
		while (i < env->nb_cmds)
		{
			free_cmds(&env->cmds[i]);
			i++;
		}
		free(env->cmds);
		env->cmds = NULL;
	}
	if (env->envp)
		ft_free_split_1(env->envp);
	free_env_list(env->env_list);
	if (isatty(STDOUT_FILENO))
		ft_putendl_fd("exit", 1);
	unlink("/tmp/.heredoc_minishell");
	rl_clear_history();
}

void	exit_minishell(t_env *env)
{
	char	**args;

	env->exit_code = 0;
	if (!env->cmds || !env->cmds[0].argv[1])
	{
		exit_clear_minishell(env);
		exit(0);
	}
	args = env->cmds[0].argv;
	env->exit_code = ft_atoi(args[1]);
	if (!is_numeric(args[1]))
	{
		ft_putstr_fd("exit: numeric argument required\n", 2);
		env->exit_code = 2;
	}
	if (args[2])
	{
		ft_putstr_fd("exit: too many arguments", 2);
		env->exit_code = 1;
		return ;
	}
	exit_clear_minishell(env);
	exit((unsigned char)env->exit_code);
}
