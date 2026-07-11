/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   find_path.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xupan <xupan@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/12 14:19:25 by mlaurent          #+#    #+#             */
/*   Updated: 2025/05/16 18:56:54 by xupan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*search_in_path(t_env *env, char *cmd)
{
	t_finder	finder;

	init_finder(&finder, env);
	if (!finder.dirs)
		return (print_and_return_null(cmd, ": No such file or directory\n",
				ENOENT));
	finder.path = try_path(&finder, cmd);
	ft_free_split(finder.dirs);
	if (!finder.path)
		print_and_return_null(cmd, ": command not found\n", ENOENT);
	return (finder.path);
}

char	*handle_direct_path(char *cmd, struct stat *st)
{
	if (stat(cmd, st) == -1)
		return (print_and_return_null(cmd, ": No such file or directory\n",
				ENOENT));
	if (S_ISDIR(st->st_mode))
		return (print_and_return_null(cmd, ": Is a directory\n", 126));
	if (access(cmd, X_OK) != 0)
		return (print_and_return_null(cmd, ": Permission denied\n", 126));
	return (ft_strdup(cmd));
}

char	*find_command_path(t_env *env, int j)
{
	char		*cmd;
	struct stat	st;

	cmd = env->cmds[j].argv[0];
	if (ft_strchr(cmd, '/'))
		return (handle_direct_path(cmd, &st));
	return (search_in_path(env, cmd));
}
