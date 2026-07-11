/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xupan <xupan@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 15:41:10 by mlaurent          #+#    #+#             */
/*   Updated: 2025/05/16 20:54:02 by xupan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	print_eof_warning(char *delimiter)
{
	ft_putstr_fd("minishell: warning: here-document ", 2);
	ft_putstr_fd("delimited by end-of-file (wanted `", 2);
	ft_putstr_fd(delimiter, 2);
	ft_putstr_fd("')\n", 2);
}

static void	process_heredoc_line(t_heredoc_data *data)
{
	if (!data->line)
	{
		print_eof_warning(data->delimiter);
		return ;
	}
	if (!ft_strcmp(data->line, data->delimiter))
	{
		free(data->line);
		exit(EXIT_SUCCESS);
	}
	if (data->expand_vars)
		data->line = expand_heredoc_variables(data->line, data->env);
	write(data->fd, data->line, ft_strlen(data->line));
	write(data->fd, "\n", 1);
	free(data->line);
}

void	create_heredoc(char *delimiter, int fd, t_env *env, bool expand_vars)
{
	t_heredoc_data	data;

	signal(SIGINT, handle_sigint_heredoc);
	signal(SIGQUIT, SIG_IGN);
	data.delimiter = delimiter;
	data.fd = fd;
	data.env = env;
	data.expand_vars = expand_vars;
	while (true)
	{
		data.line = readline("heredoc> ");
		process_heredoc_line(&data);
		if (!data.line)
			break ;
	}
	exit(EXIT_SUCCESS);
}

int	handle_heredoc(t_command *cmd, char **all, int i, t_env *env)
{
	char	*delimiter;
	bool	expand_vars;
	int		status;

	expand_vars = !is_delimiter_quoted(all[i]);
	delimiter = clean_delimiter(all[i]);
	if (!delimiter)
	{
		ft_putendl_fd("minishell: heredoc: unable to process delimiter", 2);
		return (1);
	}
	status = execute_heredoc_child(delimiter, expand_vars, env);
	free(delimiter);
	if (status)
	{
		unlink("/tmp/.heredoc_minishell");
		return (1);
	}
	input_redirection(cmd, "/tmp/.heredoc_minishell");
	return (0);
}
