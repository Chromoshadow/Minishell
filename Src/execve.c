/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execve.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xupan <xupan@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/12 16:04:26 by mlaurent          #+#    #+#             */
/*   Updated: 2025/05/16 18:36:19 by xupan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	handle_execve_or_fail(t_env *env, char *path, char **argv)
{
	if (!path)
	{
		prepare_next_line(env);
		if (errno == ENOENT)
			exit(127);
		else if (errno == 126)
			exit(126);
		else
			exit(1);
	}
	execve(path, argv, env->envp);
	free(path);
	perror("execute_commands: execve failed");
	exit(127);
}

int	handle_path_errors(char *cmd)
{
	struct stat	st;

	if (!ft_strchr(cmd, '/'))
		return (0);
	if (stat(cmd, &st) != 0)
		return (0);
	if (S_ISDIR(st.st_mode))
	{
		ft_putstr_fd(cmd, 2);
		ft_putstr_fd(": Is a directory\n", 2);
		return (1);
	}
	if (access(cmd, F_OK) == 0 && access(cmd, X_OK) != 0)
	{
		ft_putstr_fd(cmd, 2);
		ft_putstr_fd(": Permission denied\n", 2);
		return (1);
	}
	return (0);
}

int	handle_builtin(t_env *env, t_executor *executor, char **argv)
{
	if (is_builtin(argv[0]))
	{
		env->exit_status = exec_builtin(env, executor, argv);
		return (1);
	}
	return (0);
}

int	should_exit_early(char **argv)
{
	if (!argv || !argv[0])
		exit(0);
	if (ft_strcmp(argv[0], "__ENV_EMPTY__") == 0)
	{
		if (argv[1])
			return (0);
		else
			exit(0);
	}
	if (argv[0][0] == '\0')
	{
		ft_putstr_fd("Command '' not found\n", 2);
		exit(127);
	}
	return (0);
}

void	make_execve(t_env *env, t_executor *executor, int i)
{
	char	*path;

	if (env->cmds[i].fds_input == -1 || env->cmds[i].fds_output == -1)
		exit(1);
	prepare_fds(env, i, executor->pipe_fd);
	if (should_exit_early(env->cmds[i].argv))
		exit(0);
	if (handle_builtin(env, executor, env->cmds[i].argv))
		exit(env->exit_status);
	if (handle_path_errors(env->cmds[i].argv[0]))
		exit(126);
	path = find_command_path(env, i);
	handle_execve_or_fail(env, path, env->cmds[i].argv);
}
