/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   environment_variables5.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xupan <xupan@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/16 17:15:00 by xupan             #+#    #+#             */
/*   Updated: 2025/05/16 16:38:46 by xupan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	expand_d_quotes(t_expander *expander)
{
	expander->d_quotes = !expander->d_quotes;
	expander->i++;
}

void	extract_var_name(const char *cmd, t_expander *expander)
{
	if (cmd[expander->i] && (cmd[expander->i] == '_'
			|| ft_isalpha(cmd[expander->i])))
	{
		expander->end++;
		expander->i++;
		while (cmd[expander->i] && (cmd[expander->i] == '_'
				|| ft_isalnum(cmd[expander->i])))
		{
			expander->end++;
			expander->i++;
		}
	}
}

void	join_exit_status(t_expander *expander)
{
	char	*status_str;
	size_t	len;

	status_str = ft_itoa(expander->exit_status);
	if (!status_str)
		perror("join_exit_status: itoa failed");
	len = ft_strlen(status_str);
	ft_memcpy(expander->expanded + expander->j, status_str, len);
	expander->j += len;
	free(status_str);
	expander->i++;
}
