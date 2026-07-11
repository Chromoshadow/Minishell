/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quotes_removal.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xupan <xupan@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/02 15:14:07 by mlaurent          #+#    #+#             */
/*   Updated: 2025/05/03 19:42:23 by xupan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	init_unquoter(t_unquoter *unquoter, char *cmd)
{
	unquoter->i = 0;
	unquoter->j = 0;
	unquoter->s_quotes = false;
	unquoter->d_quotes = false;
	unquoter->unquoted = malloc(ft_strlen(cmd) + 1);
	if (!unquoter->unquoted)
		return ;
}

char	*remove_quotes(char *cmd)
{
	t_unquoter	unquoter;

	init_unquoter(&unquoter, cmd);
	if (!unquoter.unquoted)
		return (NULL);
	while (cmd[unquoter.i])
	{
		if (cmd[unquoter.i] == '\'' && !unquoter.d_quotes)
		{
			unquoter.s_quotes = !unquoter.s_quotes;
			unquoter.i++;
		}
		else if (cmd[unquoter.i] == '"' && !unquoter.s_quotes)
		{
			unquoter.d_quotes = !unquoter.d_quotes;
			unquoter.i++;
		}
		else
			unquoter.unquoted[unquoter.j++] = cmd[unquoter.i++];
	}
	unquoter.unquoted[unquoter.j] = '\0';
	free(cmd);
	return (unquoter.unquoted);
}

void	remove_useless_quotes(char ***all, int i)
{
	if (ft_strchr((*all)[i], '\'') || ft_strchr((*all)[i], '"'))
		(*all)[i] = remove_quotes((*all)[i]);
}
