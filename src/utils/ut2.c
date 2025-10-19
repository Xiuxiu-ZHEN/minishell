/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ut2.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xzhen <xzhen@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/11 20:37:52 by xzhen             #+#    #+#             */
/*   Updated: 2025/10/11 20:37:55 by xzhen            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	free_redir_list(t_redir *redir)
{
	t_redir	*current;
	t_redir	*next;

	current = redir;
	while (current != NULL)
	{
		next = current->next;
		if (current->str != NULL)
			free(current->str);
		if (current->path != NULL)
			free(current->path);
		free(current);
		current = next;
	}
}

void	free_cmd_list(t_data *data)
{
	t_cmd	*current;
	t_cmd	*next;

	current = data->cmd;
	while (current != NULL)
	{
		next = current->next;
		if (current->args != NULL)
			free_mem(current->args);
		if (current->redirection != NULL)
			free_redir_list(current->redirection);
		if (current->heredoc != NULL)
			free(current->heredoc);
		free(current);
		current = next;
	}
	data->cmd = NULL;
}

void	free_var_list(t_data *data)
{
	t_var	*current;
	t_var	*next;

	current = data->var;
	while (current != NULL)
	{
		next = current->next;
		if (current->name)
			free(current->name);
		if (current->value)
			free(current->value);
		free(current);
		current = next;
	}
	if (data->pwd)
		free(data->pwd);
	if (data->old_pwd)
		free(data->old_pwd);
}

int	ft_strcmp(char *s1, char *s2)
{
	int	i;

	i = 0;
	while ((s1[i] != '\0' || s2[i] != '\0') && (s1[i] == s2[i]))
		i++;
	return (s1[i] - s2[i]);
}

int	ft_nbrlen(long n)
{
	int	len;

	len = 0;
	if (n == 0)
		return (1);
	if (n < 0)
	{
		n = -n;
		len++;
	}
	while (n > 0)
	{
		n /= 10;
		len++;
	}
	return (len);
}
