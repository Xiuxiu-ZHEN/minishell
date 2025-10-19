/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   child.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xzhen <xzhen@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/11 20:41:09 by xzhen             #+#    #+#             */
/*   Updated: 2025/10/11 20:41:25 by xzhen            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	is_simple_command(t_cmd *cmd)
{
	cmd->data_p->size = ft_cmd_lstsize(cmd);
	if (cmd->data_p->size != 1)
		return (0);
	if (cmd->args[0] && (ft_strcmp(cmd->args[0], "export") == 0
			|| ft_strcmp(cmd->args[0], "unset") == 0
			|| ft_strcmp(cmd->args[0], "exit") == 0
			|| ft_strcmp(cmd->args[0], "cd") == 0))
		return (1);
	return (0);
}

void	child(t_cmd *cmd, t_data *data)
{
	char		**tab;
	char		*str;
	struct stat	statbuf;

	if (cmd->built_in != NULL)
		execute_builtin(data, cmd);
	if (cmd->args[0] && stat(cmd->args[0], &statbuf) == 0
		&& S_ISDIR(statbuf.st_mode))
		ft_execve_dir_error(cmd->args[0], data);
	if (cmd->args[0])
		str = ft_strdup(cmd->args[0]);
	else
	{
		free_pipex(data);
		free_var_list(data);
		free_cmd_list(data);
		exit(1);
	}
	tab = var_list_to_tab(data->var);
	if (execve(str, cmd->args, tab) == -1)
		ft_execve_error(str, tab, data);
}

void	ft_close_fds_child(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->size)
	{
		if (data->pipes[i])
		{
			if (data->pipes[i][0] != -1 && !isatty(data->pipes[i][0]))
				close(data->pipes[i][0]);
			if (data->pipes[i][1] != -1 && !isatty(data->pipes[i][1]))
				close(data->pipes[i][1]);
		}
		i++;
	}
}
