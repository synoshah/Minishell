/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: synoshah <synoshah@student.42abudhabi.a    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/15 14:09:27 by synoshah          #+#    #+#             */
/*   Updated: 2026/07/15 19:00:38 by synoshah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	exec_pwd(t_shell *shell)
{
	char	*cwd;

	cwd = getcwd(NULL, 0);
	if (cwd)
	{
		ft_putendl(cwd);
		free(cwd);
		shell->exit_status = EXIT_SUCCESS;
	}
	else
	{
		perror(S_ERR_PWD);
		shell->exit_status = EXIT_FAILURE;
	}
}
