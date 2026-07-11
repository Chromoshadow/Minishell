/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   environment2.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xupan <xupan@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/02 16:46:46 by xupan             #+#    #+#             */
/*   Updated: 2025/05/02 16:56:55 by xupan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	free_envp_array(char **envp, int count)
{
	int	i;

	if (!envp)
		return ;
	i = 0;
	while (i < count)
	{
		free(envp[i]);
		i++;
	}
	free(envp);
}

char	**ft_copy_envp(t_env_var *env_list)
{
	char		**envp;
	int			size;
	int			i;
	t_env_var	*curr;

	size = env_list_size(env_list);
	envp = malloc(sizeof(char *) * (size + 1));
	if (!envp)
		return (NULL);
	curr = env_list;
	i = 0;
	while (curr)
	{
		envp[i] = make_env_entry(curr);
		if (!envp[i])
		{
			free_envp_array(envp, i);
			return (NULL);
		}
		i++;
		curr = curr->next;
	}
	envp[i] = NULL;
	return (envp);
}

char	*ft_getenv(t_env_var *env_list, const char *key)
{
	while (env_list)
	{
		if (ft_strcmp(env_list->key, key) == 0)
			return (env_list->value);
		env_list = env_list->next;
	}
	return (NULL);
}

char	*make_env_entry(t_env_var *var)
{
	char	*tmp;
	char	*result;

	if (var->value)
	{
		tmp = ft_strjoin(var->key, "=");
		if (!tmp)
			return (NULL);
		result = ft_strjoin(tmp, var->value);
		free(tmp);
		if (!result)
			return (NULL);
	}
	else
		result = ft_strdup(var->key);
	return (result);
}

int	env_list_size(t_env_var *env_list)
{
	int	count;

	count = 0;
	while (env_list)
	{
		count++;
		env_list = env_list->next;
	}
	return (count);
}
