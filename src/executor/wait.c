/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wait.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xzhen <xzhen@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/11 20:43:50 by xzhen             #+#    #+#             */
/*   Updated: 2025/10/11 20:43:51 by xzhen            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

bool	ft_close_all_fds(t_data *data)
{
	t_cmd	*current;

	current = data->cmd;
	while (current != NULL)
	{
		if (current->pipe_in != -1 && !isatty(current->pipe_in))
			close(current->pipe_in);
		if (current->pipe_out != -1 && !isatty(current->pipe_out))
			close(current->pipe_out);
		current = current->next;
	}
	return (true);
}

bool	allocate_pids(t_data *data)
{
	int	i;

	i = 0;
	data->size = ft_cmd_lstsize(data->cmd);
	data->child_pids = malloc(sizeof(int) * data->size + 1);
	if (!data->child_pids)
		return (false);
	while (i < data->size)
	{
		data->child_pids[i] = -1;
		i++;
	}
	return (true);
}

bool	ft_waitpid(t_data *data)
{
	int	i;
	int	status;

	i = 0;
	status = 0;
	while (i < data->size)
	{
		if (waitpid(data->child_pids[i], &status, 0) == -1)
		{
			perror("waitpid");
			return (false);
		}
		handle_exitcode(data, status);
		i++;
	}
	return (true);
}

void	ft_redirect(t_cmd *cmd, int input, int output)
{
	if (input != STDIN_FILENO)
	{
		if (dup2(input, STDIN_FILENO) == -1)
			ft_dup2_error(cmd->data_p);
		if (input != -1)
			close(input);
	}
	if (output != STDOUT_FILENO)
	{
		if (dup2(output, STDOUT_FILENO) == -1)
			ft_dup2_error(cmd->data_p);
		if (output != -1)
			close(output);
	}
}

void	handle_exitcode(t_data *data, int status)
{
	if (WIFEXITED(status))
	{
		if (WEXITSTATUS(status) == 0)
			set_exit_code(data, 0);
		else
			set_exit_code(data, WEXITSTATUS(status));
	}
	else if (WIFSIGNALED(status))
	{
		if (WTERMSIG(status) == 2)
			set_exit_code(data, 130);
		else if (WTERMSIG(status) == 3)
			set_exit_code(data, 131);
		else
			set_exit_code(data, 128 + WTERMSIG(status));
	}
	else
		set_exit_code(data, 1);
}
