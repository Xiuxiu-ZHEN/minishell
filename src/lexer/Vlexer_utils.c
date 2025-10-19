/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Vlexer_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xzhen <xzhen@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/11 20:09:27 by xzhen             #+#    #+#             */
/*   Updated: 2025/10/11 20:11:15 by xzhen            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	is_pipe(char c)
{
	return (c == '|');
}

int	is_whitespace(char c)
{
	return (c == 32 || (c >= 9 && c <= 13));
}

int	is_separator(char c)
{
	return (c == '<' || c == '>' || c == '|');
}

int	is_word(char *str, int i, int in_quotes)
{
	if (in_quotes)
		return (1);
	if (!(is_whitespace(str[i])) && !(is_separator(str[i])))
		return (1);
	return (0);
}

int	is_redirection(char *str, int i)
{
	if (str[i] && is_separator(str[i]))
		return (1);
	return (0);
}
