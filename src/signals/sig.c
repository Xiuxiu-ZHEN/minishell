/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sig.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xzhen <xzhen@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/11 20:27:32 by xzhen             #+#    #+#             */
/*   Updated: 2025/10/11 20:28:03 by xzhen            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	heredoc_signal(int status)
{
	char	input;

	input = '\n';
	if (status == SIGINT)
	{
		ioctl(STDIN_FILENO, TIOCSTI, &input);
		rl_replace_line("", 0);
		rl_on_new_line();
		g_sig[1] = 130;
	}
}

void	c_signal(int status)
{
	if (status == SIGINT)
	{
		write(STDERR_FILENO, "\n", 1);
		g_sig[0] = 1;
	}
}

void	signal_handler(int signum)
{
	if (signum == SIGINT)
	{
		write(STDERR_FILENO, "\n", 1);
		rl_on_new_line();
		rl_replace_line("", 0);
		rl_redisplay();
		g_sig[0] = 1;
	}
	if (signum == SIGQUIT)
	{
		write(STDERR_FILENO, "Quit\n", 5);
		g_sig[0] = 131;
	}
}

void	ft_signal(t_data *data, int option)
{
	data->option = option;
	ft_signal_option(data);
}

void	ft_signal_option(t_data *data)
{
	if (data->option == EMPTY)
	{
		signal(SIGINT, signal_handler);
		signal(SIGQUIT, SIG_IGN);
	}
	else if (data->option == WRITE)
	{
		signal(SIGINT, &c_signal);
		signal(SIGQUIT, SIG_IGN);
	}
	else if (data->option == HEREDOC)
	{
		signal(SIGINT, &heredoc_signal);
		signal(SIGQUIT, SIG_IGN);
	}
	else if (data->option == CHILD)
	{
		signal(SIGINT, &c_signal);
		signal(SIGQUIT, sigquit_handler);
	}
}
