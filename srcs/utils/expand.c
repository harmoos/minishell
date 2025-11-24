/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nleoni <nleoni@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/09 19:49:01 by nleoni            #+#    #+#             */
/*   Updated: 2025/01/09 03:30:25 by nleoni           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "builtins.h"
#include "structs.h"
#include "utils.h"

static char	*check_if_sign(t_data *data, char *new_str, int **j)
{
	int		i;
	char	*str;

	str = data->exp.str_expand;
	i = 0;
	if (str[i] == '$')
		i += count_chars(data, str, str[i], i);
	if (str[i] == '\0')
	{
		free(new_str);
		new_str = ft_strdup(str);
		return (new_str);
	}
	new_str = get_exp(data, &new_str, j);
	return (new_str);
}

static char	*do_expand(t_data *data, int *i, char **new_str)
{
	char	*exp;
	char	*tmp;
	char	*str;

	str = data->exp.str_expand;
	exp = expand(data, str, *i);
	if (exp)
	{
		if (!many_chars(exp, '$'))
			*new_str = manage_exp(data, *new_str, exp, data->exp.len_exp);
		free(exp);
	}
	else if (str[*i] != '$')
	{
		tmp = create_tmp(data, str, 2);
		free(*new_str);
		*new_str = ft_strdup(tmp);
		free(tmp);
		*i = -1;
		return (*new_str);
	}
	(*i)++;
	*new_str = check_if_sign(data, *new_str, &i);
	return (*new_str);
}

char	*checking_exp(t_data *data, char **new_str)
{
	char	*str;
	int		i;

	str = data->exp.str_expand;
	i = 0;
	while (str[i])
	{
		if (str[i] == '$')
		{
			*new_str = do_expand(data, &i, new_str);
			if (i == -1)
				return (*new_str);
		}
		else if (str[i] == '\'' || str[i] == '\"')
			*new_str = do_expand_quotes(data, *new_str, &i);
		else if (str[i] != '\0')
		{
			*new_str = ft_strcat_char(data, *new_str, str[i]);
			i++;
		}
	}
	return (*new_str);
}

char	*check_expand(t_data *data, char *str)
{
	char	*new_str;

	data->exp.str_expand = str;
	data->exp.len_exp = (count_expand(data, str) + 1);
	new_str = (char *)malloc(sizeof(char) * data->exp.len_exp);
	if (!new_str)
		panic_exit(data, errno);
	ft_bzero(new_str, data->exp.len_exp);
	new_str = checking_exp(data, &new_str);
	if (last_check(str, new_str))
	{
		free(new_str);
		new_str = NULL;
	}
	data->exp.str_expand = NULL;
	return (new_str);
}
