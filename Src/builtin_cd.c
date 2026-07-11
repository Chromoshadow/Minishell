/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_cd.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 19:02:34 by mlaurent          #+#    #+#             */
/*   Updated: 2025/05/12 15:10:25 by mlaurent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	update_env(t_env *env, const char *var, const char *val)
{
	int		i;
	char	*new_var;
	int		length;

	new_var = ft_strnjoin(3, var, "=", val);
	if (!new_var)
		return (1);
	length = ft_strlen(var);
	i = 0;
	while (env->envp[i])
	{
		if (ft_strncmp(env->envp[i], var, length) == 0
			&& env->envp[i][length] == '=')
		{
			free(env->envp[i]);
			env->envp[i] = new_var;
			return (0);
		}
		i++;
	}
	free(new_var);
	return (1);
}

const char	*get_target_directory(char **args)
{
	const char	*target;

	if (!args[1])
	{
		target = getenv("HOME");
		if (!target)
			perror("cd: HOME not set");
	}
	else if (args[2])
	{
		ft_putstr_fd("cd: too many arguments\n", 2);
		return (NULL);
	}
	else
		target = args[1];
	return (target);
}

int	change_directory(const char *target)
{
	if (!target)
		return (1);
	if (chdir(target) != 0)
	{
		perror("change_directory: chdir failed");
		return (1);
	}
	return (0);
}

int	update_pwd_oldpwd(t_env *env, const char *oldpwd)
{
	char	cwd[4096];

	if (!getcwd(cwd, sizeof(cwd)))
	{
		perror("update_pwd_oldpwd: getcwd after chdir failed");
		return (1);
	}
	update_env(env, "OLDPWD", oldpwd);
	update_env(env, "PWD", cwd);
	return (0);
}

int	builtin_cd(t_env *env, char **args)
{
	char		*oldpwd;
	const char	*target;

	oldpwd = getcwd(NULL, 0);
	if (!oldpwd)
	{
		perror("builtin_cd: getcwd failed");
		return (1);
	}
	target = get_target_directory(args);
	if (change_directory(target) != 0)
	{
		free(oldpwd);
		return (1);
	}
	if (update_pwd_oldpwd(env, oldpwd) != 0)
	{
		free(oldpwd);
		return (1);
	}
	free(oldpwd);
	return (0);
}
