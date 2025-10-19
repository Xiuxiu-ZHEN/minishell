/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exp_vars.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xzhen <xzhen@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/11 20:04:21 by xzhen             #+#    #+#             */
/*   Updated: 2025/10/11 20:05:43 by xzhen            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*change_var(t_data *data, char *var_name)
{
	t_var	*current;

	current = data->var;
	while (current != NULL)
	{
		if (ft_strcmp(current->name, var_name) == 0)
		{
			return (free(var_name), ft_strdup(current->value));
		}
		current = current->next;
	}
	free(var_name);
	return (ft_strdup(""));
}

void	toggle_quotes(t_data *data, char c)
{
	if (c == '\'' && data->in_double == 0)
		data->in_single = !data->in_single;
	else if (c == '\"' && data->in_single == 0)
		data->in_double = !data->in_double;
}

void	check_for_var(t_data *data, char *str, t_cmd *current, int j)
{
	int		i;
	char	*tmp;
	char	*dest;

	i = 0;
	if (is_only_dollars(str))
		return ;
	dest = ft_strdup("");
	check_for_var2(data, &dest, &i, str);
	if (data->start < i)
	{
		tmp = ft_substr(str, data->start, i - data->start);
		dest = ft_strjoin3(dest, tmp);
	}
	free(current->args[j]);
	current->args[j] = ft_strdup(dest);
	free(dest);
}

void	expand_var_quotes(t_data *data)
{
	t_cmd	*current;
	char	*tmp;
	int		i;

	current = data->cmd;
	while (current != NULL)
	{
		i = 0;
		while (current->args[i])
		{
			if (ft_strchr(current->args[i], '$'))
			{
				data->start = 0;
				tmp = ft_strdup(current->args[i]);
				check_for_var(data, tmp, current, i);
				free(tmp);
			}
			i++;
		}
		current = current->next;
	}
}

int	find_end_var(char *str, int i)
{
	i++;
	if (str[i] && !is_alpha(str[i]))
		return (i + 1);
	while (str[i] && ((str[i] >= 'A' && str[i] <= 'Z')
			|| (str[i] >= 'a' && str[i] <= 'z')
			|| (str[i] >= '0' && str[i] <= '9')
			|| str[i] == '_' || str[i] == '?'))
		i++;
	return (i);
}
