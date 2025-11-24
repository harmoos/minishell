/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_parsing.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nleoni <nleoni@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/08 03:30:01 by nleoni            #+#    #+#             */
/*   Updated: 2024/12/13 01:12:56 by nleoni           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "builtins.h"

int	find_char(char *str, char c, int i)
{
	i++;
	while (str[i] && str[i] != c)
		i++;
	if (str[i] == c)
	{
		i++;
		return (i);
	}
	return (i);
}

/*
*	check_word is a function that returns the index of the last
*	character + 1 in a group of characters separated by an espace and/or
*	a \0.
*/

//echo abcd"efgh"ijkl"mnop"(rstu)'wxyz'	funciona mas to guardando aqui

int	check_word(char *str, int i, int len)
{
	int	r;

	r = i;
	if (r >= len || !str[i])
		return (r);
	while (r < len && str[r] != '(' && str[r] != ')'
		&& str[r] != '\'' && str[r] != '\"' && str[r] != ' ')
		r++;
	if (r < len && (str[r] == '\'' || str[r] == '\"'))
	{
		r = count_char(str, str[r], r);
		r++;
	}
	if (r < len && (str[r] != '(' && str[r] != ')' && str[r] != '\''
			&& str[r] != '\"' && str[r] != ' '))
		r = check_word(str, r, len);
	return (r);
}

static int	count_spaces(char *str, int *i, int flag)
{
	int	len;
	int	str_len;

	len = 0;
	str_len = ft_strlen(str);
	if (flag == 0)
	{
		if (*i > 0 && str[*i - 1] != ' ')
			len++;
		if ((*i + 1) < str_len && str[*i + 1] != ' ')
			len++;
	}
	if (flag == 1)
	{
		if (*i > 0 && str[*i - 1] != ' ')
			len++;
		if ((*i + 1) < str_len && str[*i + 1] != ' ')
			len++;
	}
	return (len);
}

char	*check_spaces(t_data *data, char *str)
{
	int		i;
	int		len;
	char	*new_str;

	i = 0;
	len = ft_strlen(str);
	while (str[i])
	{
		if (str[i] && (str[i] == '\'' || str[i] == '\"'))
			i = find_char(str, str[i], i);
		if (!str[i])
			break ;
		if (str[i] && ((str[i] == '<' && str[i + 1] != '<')
				|| (str[i] == '>' && str[i + 1] != '>')
				|| str[i] == '|' || str[i] == '(' || str[i] == ')'))
			len += count_spaces(str, &i, 0);
		if (str[i] && ((str[i] == '&' && str[i + 1] == '&')
				|| (str[i] == '|' && str[i + 1] == '|')
				|| (str[i] == '>' && str[i + 1] == '>')
				|| (str[i] == '<' && str[i + 1] == '<')))
			len += count_spaces(str, &i, 1);
		i++;
	}
	new_str = cpy_str_spaces(data, str, len);
	return (new_str);
}
