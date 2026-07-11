/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   commands_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xupan <xupan@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 15:55:57 by mlaurent          #+#    #+#             */
/*   Updated: 2025/05/14 18:29:01 by xupan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	init_cmds(t_command *cmd)
{
	cmd->argv = NULL;
	cmd->fds_input = STDIN_FILENO;
	cmd->fds_output = STDOUT_FILENO;
	cmd->invalid_cmd = 0;
}

void	malloc_cmd(t_command *cmd, char **all)
{
	int	i;
	int	count;

	i = 0;
	count = 0;
	while (all[i] != NULL)
	{
		if (ft_strcmp(all[i], "<<") == 0 || ft_strcmp(all[i], "<") == 0
			|| ft_strcmp(all[i], ">") == 0 || ft_strcmp(all[i], ">>") == 0)
		{
			if (all[i + 1] == NULL)
				break ;
			i += 2;
		}
		else
		{
			count++;
			i++;
		}
	}
	cmd->argv = ft_calloc(count + 1, sizeof(char *));
	if (!cmd->argv)
		return ;
}

bool	is_metachar(const char *str)
{
	return (ft_strcmp(str, "<") == 0 || ft_strcmp(str, "<<") == 0
		|| ft_strcmp(str, ">") == 0 || ft_strcmp(str, ">>") == 0);
}

void	cleanup_empty_argv(t_command *cmd)
{
	int	j;

	if (!cmd->argv || !cmd->argv[0])
		return ;
	if (cmd->argv[0] && ft_strcmp(cmd->argv[0], "__ENV_EMPTY__") == 0)
	{
		if (cmd->argv[1])
		{
			free(cmd->argv[0]);
			j = 0;
			while (cmd->argv[j + 1])
			{
				cmd->argv[j] = cmd->argv[j + 1];
				j++;
			}
			cmd->argv[j] = NULL;
		}
	}
}
