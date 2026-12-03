/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor_io.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: synoshah <synoshah@student.42abudhabi.a    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/02 14:13:16 by synoshah          #+#    #+#             */
/*   Updated: 2026/07/15 20:50:55 by synoshah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	clean_exit(t_cmd *cmd, t_shell *shell, int exit_code)
{
	if (cmd != NULL)
		free_cmds(cmd);
	if (shell != NULL && shell->env != NULL)
		free_env(shell->env);
	exit(exit_code);
}

void	route_child_io(t_cmd *cmd, int fd[2], int prev_fd)
{
	if (prev_fd != -1)
	{
		dup2(prev_fd, STDIN_FILENO);
		close(prev_fd);
	}
	if (cmd->next != NULL)
	{
		dup2(fd[1], STDOUT_FILENO);
		close(fd[0]);
		close(fd[1]);
	}
}

int	update_parent_pipes(t_cmd *cmd, int fd[2], int prev_fd)
{
	if (prev_fd != -1)
		close(prev_fd);
	if (cmd->next != NULL)
	{
		close(fd[1]);
		return (fd[0]);
	}
	return (-1);
}

void	wait_for_children(t_shell *shell, pid_t last_pid)
{
	int		status;
	int		last_status;
	pid_t	pid;

	last_status = 0;
	pid = waitpid(-1, &status, 0);
	while (pid > 0)
	{
		if (pid == last_pid)
			last_status = status;
		pid = waitpid(-1, &status, 0);
	}
	if (WIFEXITED(last_status))
		shell->exit_status = WEXITSTATUS(last_status);
	else if (WIFSIGNALED(last_status))
	{
		if (WTERMSIG(last_status) == SIGINT)
			ft_putchar_fd('\n', STDOUT_FILENO);
		else if (WTERMSIG(last_status) == SIGQUIT)
			ft_putendl_fd("Quit\n", STDOUT_FILENO);
		shell->exit_status = 128 + WTERMSIG(last_status);
	}
}

void	cleanup_heredocs(t_cmd *cmds)
{
	t_cmd	*curr;

	curr = cmds;
	while (curr != NULL)
	{
		if (curr->heredoc == 1 && curr->in_file != NULL)
			unlink(curr->in_file);
		curr = curr->next;
	}
}
