/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   b_unset.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: naastrak <naastrak@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/11 20:34:24 by xzhen             #+#    #+#             */
/*   Updated: 2025/10/14 18:03:19 by naastrak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	unset_var(t_data *data, char *str)
{
	t_var	*current;
	t_var	*previous;

	current = data->var;
	previous = NULL;
	while (current != NULL)
	{
		if (ft_strcmp(str, current->name) == 0)
		{
			if (previous == NULL)
				data->var = current->next;
			else
				previous->next = current->next;
			if (current->next)
				current->next->prev = previous;
			free(current->name);
			free(current->value);
			free(current);
			return ;
		}
		previous = current;
		current = current->next;
	}
}

void	unset_function(t_data *data, t_cmd *cmd)
{
	int		i;

	i = 1;
	read_pipe_in(cmd);
	while (cmd->args[i] != NULL)
	{
		if (ft_strcmp(cmd->args[i], "?") != 0)
			unset_var(data, cmd->args[i]);
		i++;
	}
}
