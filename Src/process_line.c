/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process_line.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/02 14:57:20 by mlaurent          #+#    #+#             */
/*   Updated: 2025/05/13 18:08:28 by mlaurent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	update_envp_and_execute(t_env *env)
{
	if (env->envp)
	{
		ft_free_split_1(env->envp);
		env->envp = NULL;
	}
	env->envp = ft_copy_envp(env->env_list);
	execute_commands(env);
}

int	split_and_parse_commands(t_env *env)
{
	env->tokens = ft_split_pipe(env->line);
	if (!env->tokens)
	{
		error_next_line(env, "process_line: ft_split_pipe failed");
		return (1);
	}
	if (make_cmds(env))
		env->exit_status = 1;
	return (0);
}

int	prepare_commands(t_env *env)
{
	env->nb_cmds = ft_count_tokens(env->line);
	if (env->nb_cmds < 0)
	{
		error_next_line(env, "process_line: quote not closed");
		return (1);
	}
	env->cmds = malloc(sizeof(t_command) * (env->nb_cmds + 1));
	if (!env->cmds)
	{
		error_next_line(env, "process_line: malloc failed");
		return (1);
	}
	env->cmds[env->nb_cmds].argv = NULL;
	return (0);
}

int	read_and_validate_input(t_env *env)
{
	env->line = readline("Minishell > ");
	handle_pending_signals(env);
	if (!env->line)
		exit_minishell(env);
	if (*env->line)
		add_history(env->line);
	if (is_invalid_pipe_syntax(env))
	{
		error_next_line(env, "syntax error: pipe");
		return (1);
	}
	return (0);
}

void	process_line(t_env *env)
{
	setup_signals();
	env->nb_cmds = 0;
	env->cmds = NULL;
	env->tokens = NULL;
	if (read_and_validate_input(env))
		return ;
	if (prepare_commands(env))
		return ;
	if (split_and_parse_commands(env))
		return ;
	update_envp_and_execute(env);
	prepare_next_line(env);
}
