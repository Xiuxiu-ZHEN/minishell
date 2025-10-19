/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exp_ut.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xzhen <xzhen@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/11 20:06:23 by xzhen             #+#    #+#             */
/*   Updated: 2025/10/11 20:06:37 by xzhen            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*find_command_path(char *str, char **bins)
{
	char	*half_path;
	char	*cmd;
	int		i;

	if (test_absolute_path(str))
		return (ft_strdup(str));
	i = 0;
	while (bins[i])
	{
		half_path = ft_strjoin2(bins[i], "/");
		cmd = ft_strjoin(half_path, str);
		if (access(cmd, F_OK | X_OK) == 0)
			return (cmd);
		free(cmd);
		i++;
	}
	return (NULL);
}

char	*expand_cmd(char *str, t_data *data)
{
	char	*cmd_path;
	char	**bins;

	bins = NULL;
	if (!str[0])
		return (NULL);
	bins = get_binarys(data);
	if (!bins)
		return (NULL);
	cmd_path = find_command_path(str, bins);
	free_mem(bins);
	if (!cmd_path)
		return (ft_strdup(str));
	return (cmd_path);
}

int	is_only_dollars(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] != '$' && !is_quote(str[i]))
			return (0);
		i++;
	}
	return (1);
}
