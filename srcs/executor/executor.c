/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: synoshah <synoshah@student.42abudhabi.a    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/18 14:27:15 by synoshah          #+#    #+#             */
/*   Updated: 2026/06/18 14:27:15 by synoshah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	run_bin(t_cmd *cmd, t_shell *sh, char *path)
{
	char	**env_a;
	int		err;

	env_a = env_list_to_array(sh->env);
	execve(path, cmd->args, env_a);
	err = errno;
	free_array(env_a);
	ft_putstr_fd("minishell: ", STDERR_FILENO);
	perror(cmd->args[0]);
	free_cmds(cmd);
	free_env(sh->env);
	if (err == ENOENT)
		exit(127);
	exit(126);
}

void	clean_args(t_cmd *cmd)
{
	int	i;
	int	j;

	i = 0;
	while (cmd->args[i] && cmd->args[i][0] == '\0')
		i++;
	if (i > 0)
	{
		j = 0;
		while (cmd->args[i + j])
		{
			cmd->args[j] = cmd->args[i + j];
			j++;
		}
		cmd->args[j] = NULL;
	}
}

static void	execute_child(t_cmd *cmd, t_shell *sh, int fd[2], int p_fd)
{
	char	*path;

	route_child_io(cmd, fd, p_fd);
	route_file_redirections(cmd, sh);
	clean_args(cmd);
	if (!cmd->args[0])
		exit(EXIT_SUCCESS);
	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_DFL);
	if (is_builtin(cmd->args[0]))
		exit(exec_builtin(cmd, sh));
	path = find_path(cmd->args[0], sh->env);
	if (!path)
	{
		ft_putstr_fd("minishell: command not found\n", 2);
		clean_exit(cmd, sh, 127);
	}
	run_bin(cmd, sh, path);
}

static void	exec_single_builtin(t_cmd *cmd, t_shell *shell)
{
	int	saved_stdout;

	if (cmd->bad_redir)
	{
		ft_putstr_fd("minishell: ", STDERR_FILENO);
		perror(cmd->bad_file);
		shell->exit_status = EXIT_FAILURE;
		return ;
	}
	saved_stdout = dup(STDOUT_FILENO);
	if (setup_builtin_redir(cmd, shell) == 0)
		exec_builtin(cmd, shell);
	dup2(saved_stdout, STDOUT_FILENO);
	close(saved_stdout);
}

void	execute_cmds(t_cmd *cmds, t_shell *shell)
{
	t_cmd	*curr;
	int		fd[2];
	int		prev_fd;
	pid_t	pid;

	if (!cmds || g_sig == SIGINT)
		return ;
	if (!cmds->next && cmds->args && cmds->args[0] && is_builtin(cmds->args[0]))
		return (exec_single_builtin(cmds, shell));
	prev_fd = -1;
	curr = cmds;
	signal(SIGINT, SIG_IGN);
	while (curr)
	{
		if (curr->next && pipe(fd) == -1)
			return ;
		pid = fork();
		if (pid == 0)
			execute_child(curr, shell, fd, prev_fd);
		prev_fd = update_parent_pipes(curr, fd, prev_fd);
		curr = curr->next;
	}
	wait_for_children(shell, pid);
	signal(SIGINT, sigint_handler);
	cleanup_heredocs(cmds);
}
