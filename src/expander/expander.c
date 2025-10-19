/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xzhen <xzhen@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/11 20:00:41 by xzhen             #+#    #+#             */
/*   Updated: 2025/10/11 20:02:31 by xzhen            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	toggle_delete_quote(int *in_quotes, char c, char *quote_char)
{
	if (*in_quotes == 0)
	{
		*in_quotes = 1;
		*quote_char = c;
	}
	else if (c == *quote_char)
	{
		*in_quotes = 0;
		*quote_char = '\0';
	}
}

char	*remove_outer_quotes(char *tmp)
{
	int		k;
	int		j;
	int		in_quotes;
	char	quote_char;
	char	*new_str;

	k = 0;
	j = 0;
	in_quotes = 0;
	quote_char = '\0';
	new_str = ft_calloc(ft_strlen(tmp) + 1, sizeof(char));
	if (!new_str)
		return (NULL);
	while (tmp[k] != '\0')
	{
		if ((tmp[k] == '\'' || tmp[k] == '\"')
			&& (in_quotes == 0 || tmp[k] == quote_char))
			toggle_delete_quote(&in_quotes, tmp[k], &quote_char);
		else
			new_str[j++] = tmp[k];
		k++;
	}
	new_str[j] = '\0';
	return (new_str);
}

void	delete_quotes(t_data *data)
{
	t_cmd	*current;
	int		i;
	char	*tmp;
	char	*new_str;

	current = data->cmd;
	while (current != NULL)
	{
		i = 0;
		while (current->args[i])
		{
			tmp = current->args[i];
			new_str = remove_outer_quotes(tmp);
			free(current->args[i]);
			current->args[i] = new_str;
			i++;
		}
		current = current->next;
	}
}

void	expander(t_data *data)
{
	char	*tmp;
	t_cmd	*current;

	expand_var_quotes(data);
	delete_quotes(data);
	current = data->cmd;
	tmp = NULL;
	while (current != NULL)
	{
		if (current->args[0] && current->args[0][0] != '$')
		{
			tmp = expand_cmd(current->args[0], data);
			if (tmp)
			{
				free(current->args[0]);
				current->args[0] = ft_strdup(tmp);
				free(tmp);
			}
		}
		current = current->next;
	}
}

void	check_for_var2(t_data *data, char **dest, int *i, char *str)
{
	char	*var_value;
	int		end;
	char	*var_name;
	char	*tmp;

	data->in_single = 0;
	data->in_double = 0;
	while (str[*i])
	{
		toggle_quotes(data, str[*i]);
		if (str[*i] && str[*i] == '$' && data->in_single == 0)
		{
			tmp = ft_substr(str, data->start, *i - data->start);
			*dest = ft_strjoin3(*dest, tmp);
			end = find_end_var(str, *i);
			var_name = ft_substr(str, *i + 1, end - *i - 1);
			var_value = change_var(data, var_name);
			*dest = ft_strjoin3(*dest, var_value);
			*i = end;
			data->start = *i;
		}
		else
			*(i) += 1;
	}
}
