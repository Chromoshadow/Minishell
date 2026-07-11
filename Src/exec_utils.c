/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xupan <xupan@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/15 16:30:35 by mlaurent          #+#    #+#             */
/*   Updated: 2025/05/16 19:45:27 by xupan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	init_executor(t_executor *executor, t_env *env)
{
	executor->child_count = 0;
	executor->pipe_fd[0] = -1;
	executor->pipe_fd[1] = -1;
	executor->child_pids = malloc(sizeof(pid_t) * env->nb_cmds);
	if (!executor->child_pids)
	{
		perror("malloc executor failed");
		exit(EXIT_FAILURE);
	}
}

static int	get_last_command_status(int status)
{
	int	last_status;

	last_status = 0;
	if (WIFEXITED(status))
		last_status = WEXITSTATUS(status);
	else if (WIFSIGNALED(status))
	{
		if (WTERMSIG(status) == SIGPIPE)
			last_status = 1;
		else
			last_status = 128 + WTERMSIG(status);
	}
	else
		last_status = 1;
	return (last_status);
}

void	wait_for_children(pid_t *pids, int count, t_env *env)
{
	int	status;
	int	i;
	int	last_status;
	int	print_newline;

	i = 0;
	last_status = 0;
	print_newline = 0;
	while (i < count)
	{
		waitpid(pids[i], &status, 0);
		if (i == count - 1)
		{
			last_status = get_last_command_status(status);
			if (WIFSIGNALED(status) && (WTERMSIG(status) == SIGINT
					|| WTERMSIG(status) == SIGQUIT))
				print_newline = 1;
		}
		i++;
	}
	env->exit_status = last_status;
	if (print_newline)
		write(STDOUT_FILENO, "\n", 1);
	restore_parent_signals();
}

void	cleanup_executor(t_executor *executor)
{
	if (executor->child_pids)
		free(executor->child_pids);
	executor->child_pids = NULL;
}
