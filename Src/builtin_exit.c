/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_exit.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 19:03:46 by mlaurent          #+#    #+#             */
/*   Updated: 2025/05/15 17:11:57 by mlaurent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	is_numeric(const char *str)
{
	int	i;

	i = 0;
	if (!str || !str[i])
		return (0);
	if (str[i] == '+' || str[i] == '-')
		i++;
	if (!str[i])
		return (0);
	while (str[i])
	{
		if (!ft_isdigit((unsigned char)str[i]))
			return (0);
		i++;
	}
	return (1);
}

void	ft_exit(t_env *env, char **args)
{
	long	exit_code;

	exit_code = 0;
	if (!args || !args[1])
	{
		exit_clear_minishell(env);
		exit(0);
	}
	if (!is_numeric(args[1]))
	{
		ft_putstr_fd("exit: numeric argument required\n", 2);
		exit_clear_minishell(env);
		exit(2);
	}
	exit_code = ft_atoi(args[1]);
	if (args[2])
	{
		ft_putstr_fd("exit: too many arguments", 2);
		env->exit_status = 1;
		return ;
	}
	exit_clear_minishell(env);
	exit((unsigned char)exit_code);
}

void	ft_exit2(char **args)
{
	long	exit_code;

	exit_code = 0;
	if (!args || !args[1])
	{
		exit(0);
	}
	if (!is_numeric(args[1]))
	{
		ft_putstr_fd("exit: numeric argument required\n", 2);
		exit(2);
	}
	exit_code = ft_atoi(args[1]);
	if (args[2])
	{
		ft_putstr_fd("exit: too many arguments", 2);
		exit(1);
	}
	exit((unsigned char)exit_code);
}
