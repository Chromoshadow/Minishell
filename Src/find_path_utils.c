/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   find_path_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xupan <xupan@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/16 19:30:25 by xupan             #+#    #+#             */
/*   Updated: 2025/05/16 19:43:25 by xupan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*print_and_return_null(char *cmd, char *msg, int err)
{
	ft_putstr_fd("minishell: ", 2);
	ft_putstr_fd(cmd, 2);
	ft_putstr_fd(msg, 2);
	errno = err;
	return (NULL);
}

void	init_finder(t_finder *finder, t_env *env)
{
	char	*path_env;

	path_env = ft_getenv(env->env_list, "PATH");
	if (!path_env)
	{
		finder->dirs = NULL;
		return ;
	}
	finder->dirs = ft_split(path_env, ':');
	finder->path = NULL;
}

char	*try_path(t_finder *finder, char *cmd)
{
	int	i;

	i = 0;
	while (finder->dirs[i])
	{
		finder->try = ft_strnjoin(3, finder->dirs[i], "/", cmd);
		if (!finder->try)
			break ;
		if (stat(finder->try, &finder->st) == 0 && !S_ISDIR(finder->st.st_mode)
			&& access(finder->try, X_OK) == 0)
		{
			finder->path = finder->try;
			break ;
		}
		free(finder->try);
		i++;
	}
	return (finder->path);
}
