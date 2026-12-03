/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: synoshah <synoshah@student.42abudhabi.a    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/15 14:09:35 by synoshah          #+#    #+#             */
/*   Updated: 2026/07/15 18:28:15 by synoshah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	exec_echo(t_cmd *cmd, t_shell *shell)
{
	int		i;
	bool	nl;

	i = 1;
	nl = true;
	while (cmd->args[i] && !ft_strcmp(cmd->args[i], ECHO_OPT_N))
	{
		nl = false;
		i++;
	}
	while (cmd->args[i])
	{
		ft_putstr(cmd->args[i]);
		if (cmd->args[i + 1])
			ft_putchar(' ');
		i++;
	}
	if (nl)
		ft_putchar('\n');
	shell->exit_status = EXIT_SUCCESS;
}
