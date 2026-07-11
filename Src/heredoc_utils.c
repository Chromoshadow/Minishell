/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/16 15:45:10 by xupan             #+#    #+#             */
/*   Updated: 2026/02/27 16:24:16 by mlaurent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <errno.h>
#include <string.h>

static int	handle_heredoc_exit(int status, t_env *env)
{
	if (WIFEXITED(status))
	{
		if (WEXITSTATUS(status) == 130)
		{
			g_signal_received = 0;
			env->exit_status = 130;
			write(STDOUT_FILENO, "\n", 1);
			return (1);
		}
		else if (WEXITSTATUS(status) == 0)
			return (0);
		else
		{
			env->exit_status = WEXITSTATUS(status);
			return (1);
		}
	}
	return (2);
}

static int	handle_heredoc_signal(int status, t_env *env)
{
	if (WIFSIGNALED(status))
	{
		if (WTERMSIG(status) == SIGINT)
		{
			g_signal_received = 0;
			env->exit_status = 130;
			write(STDOUT_FILENO, "\n", 1);
			return (1);
		}
		else
		{
			env->exit_status = 128 + WTERMSIG(status);
			return (1);
		}
	}
	return (0);
}

static int	open_heredoc_file(void)
{
	int	fd;

	fd = open("/tmp/.heredoc_minishell", O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd == -1)
	{
		ft_putstr_fd("minishell: heredoc: /tmp/.heredoc_minishell\n", 2);
		return (-1);
	}
	return (fd);
}

static int	fork_heredoc_process(char *delimiter, bool expand_vars, t_env *env,
		int fd)
{
	pid_t	pid;
	void	(*original_sigint_handler)(int);

	original_sigint_handler = signal(SIGINT, SIG_IGN);
	pid = fork();
	if (pid == -1)
	{
		signal(SIGINT, original_sigint_handler);
		close(fd);
		ft_putstr_fd("minishell: fork\n", 2);
		return (-1);
	}
	if (pid == 0)
		create_heredoc(delimiter, fd, env, expand_vars);
	return (pid);
}

int	execute_heredoc_child(char *delimiter, bool expand_vars, t_env *env)
{
	int		child_proc_status;
	pid_t	pid;
	int		fd;
	int		result;
	void	(*original_sigint_handler)(int);

	fd = open_heredoc_file();
	if (fd == -1)
		return (1);
	original_sigint_handler = signal(SIGINT, SIG_IGN);
	pid = fork_heredoc_process(delimiter, expand_vars, env, fd);
	if (pid == -1)
		return (1);
	waitpid(pid, &child_proc_status, 0);
	signal(SIGINT, original_sigint_handler);
	close(fd);
	result = handle_heredoc_exit(child_proc_status, env);
	if (result == 2)
		result = handle_heredoc_signal(child_proc_status, env);
	return (result);
}
