/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unlink.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xzhen <xzhen@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/11 20:43:20 by xzhen             #+#    #+#             */
/*   Updated: 2025/10/11 20:43:21 by xzhen            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ft_unlink_heredocs(t_data *data)
{
	t_cmd	*current_cmd;
	t_redir	*current_redir;

	current_cmd = data->cmd;
	while (current_cmd != NULL)
	{
		current_redir = current_cmd->redirection;
		while (current_redir != NULL)
		{
			if (current_redir->id == LESS_LESS)
				unlink(current_redir->next->str);
			current_redir = current_redir->next;
		}
		current_cmd = current_cmd->next;
	}
}

void	ft_execve_error(char *str, char **tab, t_data *data)
{
	ft_putstr_fd(str, 2);
	ft_putstr_fd(" command not found\n", 2);
	handle_exitcode(data, 127);
	free(str);
	free_mem(tab);
	free_pipex(data);
	free_var_list(data);
	free_cmd_list(data);
	exit(127);
}
