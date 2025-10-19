/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   b_exit.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: naastrak <naastrak@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/11 20:31:21 by xzhen             #+#    #+#             */
/*   Updated: 2025/10/15 15:42:57 by naastrak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ft_free_and_exit(t_data *data, int exit_code)
{
	if (ft_cmd_lstsize(data->cmd) == 1)
		rl_clear_history();
	set_exit_code(data, exit_code);
	free_var_list(data);
	free_pipex(data);
	free_cmd_list(data);
	exit(exit_code);
}

void	exit_function(t_data *data, t_cmd *cmd)
{
	long long	nb;

	printf("exit\n");
	read_pipe_in(cmd);
	if (!cmd->args[1])
		ft_free_and_exit(data, data->exit_code);
	nb = ft_atolli(cmd->args[1]);
	if (!is_strnum(cmd->args[1]) || nb > LLONG_MAX || nb < LLONG_MIN)
	{
		ft_putstr_fd("minishell: exit: ", 2);
		ft_putstr_fd(cmd->args[1], 2);
		ft_putstr_fd(": numeric argument required\n", 2);
		ft_free_and_exit(data, 255);
	}
	if (tab_size(cmd->args) > 2)
	{
		ft_putstr_fd("minishell: exit: too many arguments\n", 2);
		set_exit_code(data, 1);
		return ;
	}
	nb = (nb % 256 + 256) % 256;
	ft_free_and_exit(data, nb);
}

long long int	ft_atolli(const char *str)
{
	long long int	res;
	int				sign;
	int				i;

	i = 0;
	res = 0;
	sign = 1;
	while (is_whitespace(str[i]))
		i++;
	if (str[i] == '-' || str[i] == '+')
	{
		if (str[i] == '-')
			sign = -1;
		i++;
	}
	while (str[i])
	{
		res = res * 10 + str[i] - '0';
		i++;
	}
	return (res * sign);
}
