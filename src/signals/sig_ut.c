/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sig_ut.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xzhen <xzhen@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/11 20:28:45 by xzhen             #+#    #+#             */
/*   Updated: 2025/10/11 20:28:47 by xzhen            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	sigquit_handler(int signum)
{
	const char	*msg;

	if (signum == SIGQUIT)
	{
		msg = "Quit (core dumped)\n";
		write(STDERR_FILENO, msg, ft_strlen(msg));
		g_sig[0] = 1;
	}
}

void	globals_init(void)
{
	g_sig[0] = 0;
	g_sig[1] = 0;
}

void	global_c(t_data *data)
{
	g_sig[0] = 0;
	set_exit_code(data, 130);
}
