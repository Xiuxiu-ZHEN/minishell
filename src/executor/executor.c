/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xzhen <xzhen@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/11 20:42:05 by xzhen             #+#    #+#             */
/*   Updated: 2025/10/11 20:42:07 by xzhen            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	execute_builtin(t_data *data, t_cmd *cmd)
{
	cmd->built_in(data, cmd);
	free_pipex(data);
	free_var_list(data);
	free_cmd_list(data);
	exit(0);
}

void	parent_routine(int index, int pid, t_cmd *cmd)
{
	cmd->data_p->child_pids[index] = pid;
	if (cmd->pipe_out != STDOUT_FILENO && cmd->pipe_out != -1)
		close(cmd->pipe_out);
	if (cmd->pipe_in != STDIN_FILENO && cmd->pipe_in != -1)
		close(cmd->pipe_in);
}

int	executor(t_data *data)
{
	if (!syntax_check(data))
		return (ft_putstr_fd("syntax error\n", 2), 0);
	if (is_simple_command(data->cmd))
		return (data->cmd->built_in(data, data->cmd), 1);
	if (!ft_create_pipes(data))
	{
		perror("pipe creation failed");
		return (free_data(data, EXIT_FAILURE), 0);
	}
	if (data->size > 1)
		ft_assign_pipes(data);
	if (!ft_execute_pipeline(data))
		return (free_data(data, EXIT_FAILURE), 0);
	return (1);
}

bool	ft_execute_pipeline(t_data *data)
{
	t_cmd	*current;
	int		i;

	current = data->cmd;
	i = 0;
	if (!allocate_pids(data))
		return (false);
	if (!ft_heredoc_handler(data))
		return (ft_unlink_heredocs(data), false);
	if (g_sig[1] == 1)
	{
		ft_unlink_heredocs(data);
		g_sig[1] = 0;
		return (ft_close_all_fds(data), set_exit_code(data, 130), true);
	}
	while (current != NULL)
	{
		ft_signal(data, CHILD);
		if (!ft_execute_cmd(current, i))
			return (false);
		current = current->next;
		i++;
	}
	ft_unlink_heredocs(data);
	return (ft_waitpid(data), ft_close_all_fds(data), true);
}

bool	ft_execute_cmd(t_cmd *cmd, int index)
{
	pid_t	pid;

	if (!ft_open_redir2(cmd->redirection))
		return (free_data(cmd->data_p, EXIT_FAILURE), false);
	pid = fork();
	if (pid == -1)
		return (perror("fork"), false);
	if (pid == 0)
	{
		ft_redirect(cmd, cmd->pipe_in, cmd->pipe_out);
		ft_close_fds_child(cmd->data_p);
		child(cmd, cmd->data_p);
	}
	else
		parent_routine(index, pid, cmd);
	return (true);
}
