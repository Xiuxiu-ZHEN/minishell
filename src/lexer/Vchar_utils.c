/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Vchar_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: naastrak <naastrak@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/11 20:25:07 by xzhen             #+#    #+#             */
/*   Updated: 2025/10/15 15:07:07 by naastrak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "libft.h"

int	is_quote(char c)
{
	return (c == '\'' || c == '"');
}

int	is_single_quote(char c)
{
	return (c == '\'');
}

int	is_double_quote(char c)
{
	return (c == '"');
}

int	is_num(char c)
{
	return (c >= '0' && c <= '9');
}

int	is_strnum(const char *str)
{
	int	i;
	int	digit;

	i = 0;
	digit = 0;
	while (is_whitespace(str[i]))
		i++;
	if (str[i] == '+' || str[i] == '-')
		i++;
	while (is_whitespace(str[i]))
		return (0);
	while (ft_isdigit(str[i]))
	{
		digit = 1;
		i++;
	}
	while (is_whitespace(str[i]))
		i++;
	return (digit && str[i] == '\0');
}
