/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor_redir.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: synoshah <synoshah@student.42abudhabi.a    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/15 19:18:25 by synoshah          #+#    #+#             */
/*   Updated: 2026/07/15 20:40:17 by synoshah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	route_in_redir(t_cmd *cmd, t_shell *shell)
{
	int	file_fd;

	if (cmd->in_file != NULL)
	{
		file_fd = open(cmd->in_file, O_RDONLY);
		if (file_fd == -1)
			clean_exit(cmd, shell, EXIT_FAILURE);
		dup2(file_fd, STDIN_FILENO);
		close(file_fd);
	}
}

static void	route_out_redir(t_cmd *cmd, t_shell *shell)
{
	int	file_fd;

	if (cmd->out_file != NULL)
	{
		if (cmd->append == 1)
			file_fd = open(cmd->out_file, O_WRONLY | O_CREAT | O_APPEND, 0644);
		else
			file_fd = open(cmd->out_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
		if (file_fd == -1)
			clean_exit(cmd, shell, EXIT_FAILURE);
		dup2(file_fd, STDOUT_FILENO);
		close(file_fd);
	}
}

void	route_file_redirections(t_cmd *cmd, t_shell *shell)
{
	if (cmd->bad_redir)
	{
		perror(cmd->bad_file);
		clean_exit(cmd, shell, EXIT_FAILURE);
	}
	route_in_redir(cmd, shell);
	route_out_redir(cmd, shell);
}

int	setup_builtin_redir(t_cmd *cmd, t_shell *shell)
{
	int	out_fd;

	if (cmd->out_file == NULL)
		return (0);
	if (cmd->append)
		out_fd = open(cmd->out_file, O_WRONLY | O_CREAT | O_APPEND, 0644);
	else
		out_fd = open(cmd->out_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (out_fd == -1)
	{
		shell->exit_status = 1;
		return (-1);
	}
	dup2(out_fd, STDOUT_FILENO);
	close(out_fd);
	return (0);
}

bool	is_builtin(char *cmd)
{
	if (!cmd)
		return (false);
	if (!ft_strcmp(cmd, CD) || !ft_strcmp(cmd, EXIT) || !ft_strcmp(cmd, ENV)
		|| !ft_strcmp(cmd, PWD) || !ft_strcmp(cmd, ECHO)
		|| !ft_strcmp(cmd, EXPORT)
		|| !ft_strcmp(cmd, UNSET))
		return (true);
	return (false);
}
