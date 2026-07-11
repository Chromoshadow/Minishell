/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_export.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xupan <xupan@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 19:04:31 by mlaurent          #+#    #+#             */
/*   Updated: 2025/05/16 17:48:14 by xupan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	is_valid_identifier(const char *str)
{
	int	i;

	if (!str || (!ft_isalpha(str[0]) && str[0] != '_'))
		return (0);
	i = 1;
	while (str[i] && str[i] != '=')
	{
		if (!ft_isalnum(str[i]) && str[i] != '_')
			return (0);
		i++;
	}
	return (1);
}

void	update_or_add_env(t_env_var **env, const char *key, const char *value)
{
	t_env_var	*curr;
	int			found;

	curr = *env;
	found = 0;
	while (curr)
	{
		if (ft_strcmp(curr->key, key) == 0)
		{
			found = 1;
			if (value)
			{
				free(curr->value);
				curr->value = ft_strdup(value);
			}
			break ;
		}
		curr = curr->next;
	}
	if (!found)
		add_env_var(env, new_env_var(key, value));
}

void	print_export_env(t_env_var *env_list)
{
	while (env_list)
	{
		if (env_list->value)
			ft_printf("declare -x %s=\"%s\"\n", env_list->key, env_list->value);
		else
			ft_printf("declare -x %s\n", env_list->key);
		env_list = env_list->next;
	}
}

int	handle_export_argument(char *arg, t_env_var **env_list)
{
	char	*eq;
	char	*key;
	char	*value;

	if (!is_valid_identifier(arg))
	{
		ft_putstr_fd(" not a valid identifier\n", 2);
		return (1);
	}
	eq = ft_strchr(arg, '=');
	if (eq)
	{
		key = ft_substr(arg, 0, eq - arg);
		value = ft_strdup(eq + 1);
	}
	else
	{
		key = ft_strdup(arg);
		value = NULL;
	}
	if (key)
		update_or_add_env(env_list, key, value);
	free(key);
	free(value);
	return (0);
}

int	builtin_export(char **args, t_env_var **env_list)
{
	int	i;

	if (!args[1])
	{
		print_export_env(*env_list);
		return (0);
	}
	i = 1;
	while (args[i])
	{
		if (handle_export_argument(args[i], env_list))
			return (1);
		i++;
	}
	return (0);
}
