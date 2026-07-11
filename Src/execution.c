/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xupan <xupan@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/02 15:05:14 by mlaurent          #+#    #+#             */
/*   Updated: 2025/05/16 18:56:53 by xupan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	handle_input_redirection(t_env *env, int i)
{
	if (env->cmds[i].fds_input != STDIN_FILENO && env->cmds[i].fds_input != -1)
	{
		if (dup2(env->cmds[i].fds_input, STDIN_FILENO) == -1)
			exit(1);
		close(env->cmds[i].fds_input);
	}
	else if (env->prev_pipe_fd[0] != -1)
	{
		if (dup2(env->prev_pipe_fd[0], STDIN_FILENO) == -1)
			exit(1);
	}
}

void	handle_output_redirection(t_env *env, int i, int pipe_fd[2])
{
	if (env->cmds[i].fds_output != STDOUT_FILENO
		&& env->cmds[i].fds_output != -1)
	{
		if (dup2(env->cmds[i].fds_output, STDOUT_FILENO) == -1)
			exit(1);
		close(env->cmds[i].fds_output);
	}
	else if (env->cmds[i + 1].argv)
	{
		if (dup2(pipe_fd[1], STDOUT_FILENO) == -1)
			exit(1);
	}
}

void	prepare_fds(t_env *env, int i, int pipe_fd[2])
{
	handle_input_redirection(env, i);
	handle_output_redirection(env, i, pipe_fd);
	if (env->prev_pipe_fd[0] != -1)
		close(env->prev_pipe_fd[0]);
	if (env->prev_pipe_fd[1] != -1)
		close(env->prev_pipe_fd[1]);
	if (env->cmds[i + 1].argv)
	{
		close(pipe_fd[0]);
		close(pipe_fd[1]);
	}
}

void	prepare_fds_for_builtin(t_env *env, int i)
{
	if (env->cmds[i].fds_input != STDIN_FILENO && env->cmds[i].fds_input != -1)
	{
		if (dup2(env->cmds[i].fds_input, STDIN_FILENO) == -1)
		{
			ft_putstr_fd("minishell: dup2 error\n", 2);
			env->exit_status = 1;
			return ;
		}
	}
	if (env->cmds[i].fds_output != STDOUT_FILENO
		&& env->cmds[i].fds_output != -1)
	{
		if (dup2(env->cmds[i].fds_output, STDOUT_FILENO) == -1)
		{
			ft_putstr_fd("minishell: dup2 error\n", 2);
			env->exit_status = 1;
			return ;
		}
	}
}

void	execute_commands(t_env *env)
{
	int			i;
	t_executor	executor;

	init_executor(&executor, env);
	i = 0;
	while (i < env->nb_cmds)
	{
		if (!init_and_check_pipe(env, &executor, i))
			return ;
		if (handle_invalid_or_builtin(env, &executor, i))
		{
			i++;
			continue ;
		}
		if (!make_fork(env, &executor, i))
			return ;
		i++;
	}
	if (executor.child_count > 0)
		wait_for_children(executor.child_pids, executor.child_count, env);
	cleanup_executor(&executor);
}
