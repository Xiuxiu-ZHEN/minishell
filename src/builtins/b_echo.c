/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   b_echo.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: naastrak <naastrak@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/11 20:30:58 by xzhen             #+#    #+#             */
/*   Updated: 2025/10/15 15:30:57 by naastrak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	is_n_option(char *str)
{
	int	i;

	i = 0;
	if (str[i++] != '-')
		return (0);
	while (str[i] != '\0')
	{
		if (str[i] != 'n')
			return (0);
		i++;
	}
	return (1);
}

void	echo_function(t_data *data, t_cmd *cmd)
{
	int		option_flag;
	int		i;

	(void)data;
	read_pipe_in(cmd);
	i = 1;
	option_flag = 0;
	if (cmd->args && cmd->args[1] != NULL)
		option_flag = is_n_option(cmd->args[1]);
	if (option_flag == 1)
		i = 2;
	while (cmd->args[i] && is_n_option(cmd->args[i]) == 1)
		i++;
	while (cmd->args[i])
	{
		printf("%s", cmd->args[i]);
		if (cmd->args[i + 1])
			printf(" ");
		i++;
	}
	if (option_flag == 0)
		printf("\n");
}
