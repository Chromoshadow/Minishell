/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirections.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xupan <xupan@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 15:44:54 by mlaurent          #+#    #+#             */
/*   Updated: 2025/05/17 16:34:36 by xupan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	input_redirection(t_command *cmd, char *file)
{
	if (cmd->fds_input != STDIN_FILENO && cmd->fds_input != -1)
		close(cmd->fds_input);
	cmd->fds_input = open(file, O_RDONLY);
	if (cmd->fds_input == -1)
	{
		cmd->invalid_cmd = 1;
		return (1);
	}
	return (0);
}

int	output_redirection(t_command *cmd, char *file, bool append)
{
	if (cmd->fds_output != STDOUT_FILENO && cmd->fds_output != -1)
		close(cmd->fds_output);
	if (append == true)
	{
		cmd->fds_output = open(file, O_WRONLY | O_CREAT | O_APPEND, 0644);
		if (cmd->fds_output == -1)
		{
			cmd->invalid_cmd = 1;
			return (1);
		}
	}
	else
	{
		cmd->fds_output = open(file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
		if (cmd->fds_output == -1)
		{
			cmd->invalid_cmd = 1;
			return (1);
		}
	}
	return (0);
}

int	handle_single_redirect(t_command *cmd, char **all, int *i, const char *type)
{
	int	file;

	file = 0;
	if (!all[*i + 1] || is_metachar(all[*i + 1]))
		return (ft_putstr_fd("syntax error : redirection\n", 2), 1);
	if (ft_strcmp(type, "<") == 0)
		file = input_redirection(cmd, all[*i + 1]);
	else if (ft_strcmp(type, ">") == 0)
		file = output_redirection(cmd, all[*i + 1], false);
	else if (ft_strcmp(type, ">>") == 0)
		file = output_redirection(cmd, all[*i + 1], true);
	if (file)
		return (1);
	*i += 2;
	return (0);
}

// Helper functions for heredoc handling
int	handle_heredoc_redirect(t_command *cmd, char **all, int *i, t_env *env)
{
	if (!all[*i + 1])
	{
		ft_putendl_fd("syntax error near unexpected token `newline'", 2);
		return (1);
	}
	if (is_metachar(all[*i + 1]))
	{
		ft_putendl_fd("syntax error near unexpected token", 2);
		return (1);
	}
	if (handle_heredoc(cmd, all, *i + 1, env))
		return (1);
	*i += 2;
	return (0);
}

// Main redirection handling
int	handle_redirection(t_command *cmd, char **all, int *i,
			t_redirect_data *data)
{
	if (ft_strcmp(all[*i], "<") == 0 || ft_strcmp(all[*i], ">") == 0
		|| ft_strcmp(all[*i], ">>") == 0)
	{
		return (handle_single_redirect(cmd, all, i, all[*i]));
	}
	else if (ft_strcmp(all[*i], "<<") == 0)
	{
		if (!all[*i + 1])
			return (1);
		*i += 2;
		return (0);
	}
	else
		return (append_arg(cmd, all[*i], data->j), (*i)++, 0);
}
