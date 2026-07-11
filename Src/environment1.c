/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   environment1.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xupan <xupan@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 19:05:15 by mlaurent          #+#    #+#             */
/*   Updated: 2025/05/02 16:56:51 by xupan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	free_env_list(t_env_var *env)
{
	t_env_var	*next;

	while (env)
	{
		next = env->next;
		free(env->key);
		free(env->value);
		free(env);
		env = next;
	}
}

t_env_var	*new_env_var(const char *key, const char *value)
{
	t_env_var	*node;

	node = malloc(sizeof(t_env_var));
	if (!node)
		return (NULL);
	node->key = ft_strdup(key);
	if (!node->key)
	{
		free(node);
		return (NULL);
	}
	if (value)
	{
		node->value = ft_strdup(value);
		if (!node->value)
		{
			free(node->key);
			free(node);
			return (NULL);
		}
	}
	else
		node->value = NULL;
	node->next = NULL;
	return (node);
}

void	add_env_var(t_env_var **env_list, t_env_var *new_node)
{
	t_env_var	*curr;

	if (!*env_list)
		*env_list = new_node;
	else
	{
		curr = *env_list;
		while (curr->next)
			curr = curr->next;
		curr->next = new_node;
	}
}

int	add_env_entry(t_env_var **env_list, char *entry)
{
	char		*eq;
	char		*key;
	char		*value;
	t_env_var	*node;

	eq = ft_strchr(entry, '=');
	if (eq)
	{
		key = ft_substr(entry, 0, eq - entry);
		value = ft_strdup(eq + 1);
	}
	else
	{
		key = ft_strdup(entry);
		value = NULL;
	}
	if (!key || (eq && !value))
		return (free(key), free(value), 1);
	node = new_env_var(key, value);
	free(key);
	free(value);
	if (!node)
		return (1);
	add_env_var(env_list, node);
	return (0);
}

void	init_env_list(t_env *env, t_env_var **env_list, char **envp)
{
	int	i;

	i = 0;
	while (envp[i])
	{
		if (add_env_entry(env_list, envp[i]))
		{
			error_exit(env, "Failed to initialize environment variables");
			return ;
		}
		i++;
	}
}
