/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_env.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 19:03:06 by mlaurent          #+#    #+#             */
/*   Updated: 2025/05/01 19:03:20 by mlaurent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	builtin_env(t_env_var *env_list)
{
	while (env_list)
	{
		if (env_list->value)
			ft_printf("%s=%s\n", env_list->key, env_list->value);
		env_list = env_list->next;
	}
}
