/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pre_parsing.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nleoni <nleoni@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/08 03:34:44 by nleoni            #+#    #+#             */
/*   Updated: 2024/12/13 01:15:26 by nleoni           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "builtins.h"
#include "structs.h"
#include "utils.h"

static char	*process_others(char *str, char *new_str, int *i, int *j)
{
	new_str[*j] = str[*i];
	(*j)++;
	(*i)++;
	return (new_str);
}

static char	*process_double_chars(char *str, char *new_str, int *i, int *j)
{
	if (*i != 0 && str[*i - 1] && str[*i - 1] != ' ')
	{
		new_str[*j] = ' ';
		(*j)++;
	}
	new_str[*j] = str[*i];
	(*j)++;
	new_str[*j] = str[*i];
	(*j)++;
	(*i)++;
	if (str[*i] && str[*i + 1] != ' ')
	{
		new_str[*j] = ' ';
		(*j)++;
	}
	(*i)++;
	return (new_str);
}

static char	*process_single_chars(char *str, char *new_str, int *i, int *j)
{
	int	len;

	len = ft_strlen(str);
	if (*i > 0 && str[*i - 1] != ' ')
	{
		new_str[*j] = ' ';
		(*j)++;
	}
	new_str[*j] = str[*i];
	(*j)++;
	if ((*i + 1) < len && str[*i + 1] != ' ')
	{
		new_str[*j] = ' ';
		(*j)++;
	}
	(*i)++;
	return (new_str);
}

static char	*process_special_chars(char *str, char *new_str, int *i, int *j)
{
	char	c;

	c = str[*i];
	new_str[*j] = str[*i];
	(*j)++;
	(*i)++;
	while (str[*i] != c)
	{
		new_str[*j] = str[*i];
		(*j)++;
		(*i)++;
	}
	new_str[*j] = str[*i];
	(*j)++;
	(*i)++;
	return (new_str);
}

char	*cpy_str_spaces(t_data *data, char *str, int len)
{
	int		i;
	int		j;
	char	*new_str;

	i = 0;
	j = 0;
	new_str = (char *)malloc(sizeof(char) * (len + 1));
	if (!new_str)
		panic_exit(data, errno);
	while (str[i])
	{
		if (str[i] == '\'' || str[i] == '\"')
			new_str = process_special_chars(str, new_str, &i, &j);
		else if (str[i] && is_char(str[i], str[i + 1], 1))
			new_str = process_single_chars(str, new_str, &i, &j);
		else if (str[i] && is_char(str[i], str[i + 1], 2))
			new_str = process_double_chars(str, new_str, &i, &j);
		else if (str[i])
			new_str = process_others(str, new_str, &i, &j);
		else
			break ;
	}
	new_str[j] = '\0';
	return (new_str);
}
