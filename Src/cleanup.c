/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xupan <xupan@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/02 15:27:06 by mlaurent          #+#    #+#             */
/*   Updated: 2025/05/04 18:21:05 by xupan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ft_free_split_1(char **split)
{
	int	i;

	i = 0;
	if (!split)
		return ;
	while (split[i])
	{
		free(split[i]);
		split[i] = NULL;
		i++;
	}
	free(split[i]);
	split[i] = NULL;
	free(split);
	split = NULL;
}

void	free_cmds(t_command *cmd)
{
	if (cmd->argv)
	{
		ft_free_split_1(cmd->argv);
		cmd->argv = NULL;
	}
	if (cmd->fds_input != STDIN_FILENO && cmd->fds_input != -1)
	{
		close(cmd->fds_input);
		cmd->fds_input = STDIN_FILENO;
	}
	if (cmd->fds_output != STDOUT_FILENO && cmd->fds_output != -1)
	{
		close(cmd->fds_output);
		cmd->fds_output = STDOUT_FILENO;
	}
}

void	prepare_next_line(t_env *env)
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
	{
		ft_free_split_1(env->envp);
		env->envp = NULL;
	}
	env->nb_cmds = 0;
	unlink("/tmp/.heredoc_minishell");
}

void	error_next_line(t_env *env, char *str)
{
	int	i;

	i = 0;
	ft_printf("%s\n", str);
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
	{
		ft_free_split_1(env->envp);
		env->envp = NULL;
	}
}
