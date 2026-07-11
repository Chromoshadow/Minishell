/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   close_fds.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/12 15:38:06 by mlaurent          #+#    #+#             */
/*   Updated: 2025/05/13 17:16:50 by mlaurent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	close_command_fds(t_command *cmd)
{
	if (cmd->fds_input != STDIN_FILENO && cmd->fds_input != -1)
		close(cmd->fds_input);
	if (cmd->fds_output != STDOUT_FILENO && cmd->fds_output != -1)
		close(cmd->fds_output);
}

void	update_or_close_pipe(t_env *env, int i, int pipe_fd[2])
{
	if (env->cmds[i + 1].argv)
	{
		env->prev_pipe_fd[0] = pipe_fd[0];
		env->prev_pipe_fd[1] = pipe_fd[1];
	}
	else
	{
		if (pipe_fd[0] != -1)
			close(pipe_fd[0]);
		if (pipe_fd[1] != -1)
			close(pipe_fd[1]);
		env->prev_pipe_fd[0] = -1;
		env->prev_pipe_fd[1] = -1;
	}
}

void	close_previous_pipe(t_env *env)
{
	if (env->prev_pipe_fd[0] != -1)
	{
		close(env->prev_pipe_fd[0]);
		env->prev_pipe_fd[0] = -1;
	}
	if (env->prev_pipe_fd[1] != -1)
	{
		close(env->prev_pipe_fd[1]);
		env->prev_pipe_fd[1] = -1;
	}
}

void	close_fds(t_env *env, int i, int pipe_fd[2])
{
	close_previous_pipe(env);
	update_or_close_pipe(env, i, pipe_fd);
	close_command_fds(&env->cmds[i]);
}
