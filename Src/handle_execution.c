/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_execution.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xupan <xupan@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/12 16:35:09 by mlaurent          #+#    #+#             */
/*   Updated: 2025/05/16 20:56:03 by xupan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	handle_single_builtin(t_env *env, t_executor *executor, int i)
{
	int	saved_stdin;
	int	saved_stdout;

	if (env->nb_cmds != 1 || !is_builtin(env->cmds[i].argv[0]))
		return (0);
	saved_stdin = dup(STDIN_FILENO);
	saved_stdout = dup(STDOUT_FILENO);
	setup_signals_child();
	prepare_fds_for_builtin(env, i);
	env->exit_status = exec_builtin(env, executor, env->cmds[i].argv);
	dup2(saved_stdin, STDIN_FILENO);
	dup2(saved_stdout, STDOUT_FILENO);
	if (saved_stdin != -1)
		close(saved_stdin);
	if (saved_stdout != -1)
		close(saved_stdout);
	if (env->cmds[i].fds_input != STDIN_FILENO && env->cmds[i].fds_input != -1)
		close(env->cmds[i].fds_input);
	if (env->cmds[i].fds_output != 1 && env->cmds[i].fds_output != -1)
		close(env->cmds[i].fds_output);
	restore_parent_signals();
	return (1);
}

void	invalid_commands(t_env *env, t_executor *executor, int i)
{
	env->exit_status = 1;
	if (env->cmds[i].fds_input == -1)
		ft_putstr_fd("minishell: No such file or directory\n", 2);
	else if (env->cmds[i].fds_output == -1)
		ft_putstr_fd("minishell: Permission denied\n", 2);
	if (env->cmds[i].fds_input != STDIN_FILENO && env->cmds[i].fds_input != -1)
		close(env->cmds[i].fds_input);
	if (env->cmds[i].fds_output != 1 && env->cmds[i].fds_output != -1)
		close(env->cmds[i].fds_output);
	if (i + 1 < env->nb_cmds)
	{
		env->prev_pipe_fd[0] = executor->pipe_fd[0];
		if (executor->pipe_fd[1] != -1)
			close(executor->pipe_fd[1]);
		env->prev_pipe_fd[1] = -1;
	}
	else
	{
		if (executor->pipe_fd[0] != -1)
			close(executor->pipe_fd[0]);
		if (executor->pipe_fd[1] != -1)
			close(executor->pipe_fd[1]);
		env->prev_pipe_fd[0] = -1;
		env->prev_pipe_fd[1] = -1;
	}
}

int	make_fork(t_env *env, t_executor *executor, int i)
{
	executor->pid = fork();
	if (executor->pid == -1)
	{
		perror("execute_commands : fork failed");
		cleanup_executor(executor);
		exit(EXIT_FAILURE);
	}
	if (executor->pid == 0)
	{
		reset_signals();
		if (executor->child_pids)
			free(executor->child_pids);
		executor->child_pids = NULL;
		make_execve(env, executor, i);
		exit(EXIT_FAILURE);
	}
	else
	{
		signal(SIGINT, SIG_IGN);
		signal(SIGQUIT, SIG_IGN);
		executor->child_pids[executor->child_count++] = executor->pid;
		close_fds(env, i, executor->pipe_fd);
	}
	return (1);
}

int	handle_invalid_or_builtin(t_env *env, t_executor *executor, int i)
{
	if (env->cmds[i].invalid_cmd)
	{
		invalid_commands(env, executor, i);
		return (1);
	}
	if (handle_single_builtin(env, executor, i))
	{
		cleanup_executor(executor);
		return (1);
	}
	return (0);
}

int	init_and_check_pipe(t_env *env, t_executor *executor, int i)
{
	if ((i + 1 < env->nb_cmds) && pipe(executor->pipe_fd) == -1)
	{
		perror("pipe failed");
		cleanup_executor(executor);
		exit(EXIT_FAILURE);
	}
	return (1);
}
