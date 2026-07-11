/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xupan <xupan@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/02 15:51:11 by mlaurent          #+#    #+#             */
/*   Updated: 2025/05/02 16:56:47 by xupan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	init_env(t_env *env, char *envp[])
{
	env->line = NULL;
	env->tokens = NULL;
	env->nb_cmds = 0;
	env->cmds = NULL;
	env->envp = NULL;
	env->env_list = NULL;
	init_env_list(env, &(env->env_list), envp);
	env->exit_status = 0;
	env->prev_pipe_fd[0] = -1;
	env->prev_pipe_fd[1] = -1;
}

int	main(int argc, char *argv[], char *envp[])
{
	t_env	env;

	if (argc != 1 || argv[1])
	{
		ft_printf("Usage: %s\n", argv[0]);
		return (1);
	}
	setup_signals();
	init_env(&env, envp);
	while (true)
		process_line(&env);
	return (EXIT_SUCCESS);
}
