/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_quotes.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nleoni <nleoni@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/17 22:16:45 by nleoni            #+#    #+#             */
/*   Updated: 2025/01/14 18:34:08 by espinto-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "builtins.h"
#include "structs.h"
#include "utils.h"

static char	*manage_expand_quotes(t_data *data, char *new_str, int *i)
{
	char	*exp;
	char	*str;

	str = data->exp.str_expand;
	exp = expand(data, str, *i);
	if (exp)
		new_str = manage_exp(data, new_str, exp, data->exp.len_exp);
	else if (print_sign(str, *i))
		new_str = ft_strcat_char(data, new_str, '$');
	(*i)++;
	while ((str[*i] >= '0' && str[*i] <= '9')
		|| (str[*i] >= 'a' && str[*i] <= 'z')
		|| (str[*i] >= 'A' && str[*i] <= 'Z'))
		(*i)++;
	free(exp);
	return (new_str);
}

static int	deux_count_char(char *str, char c, int i)
{
	int	len;

	len = (int)ft_strlen(str);
	while (i < len && str[i] != c)
		i++;
	if (str[i] == c)
		return (i);
	return (0);
}

static char	*look_for_sign(t_data *data, char **new_str, char c, int *i)
{
	char	*str;

	str = data->exp.str_expand;
	if (str[*i] == '$' && c != '\'')
	{
		data->exp.no_split = 1;
		*new_str = manage_expand_quotes(data, *new_str, i);
	}
	else if (str[*i] != c)
	{
		*new_str = ft_strcat_char(data, *new_str, str[*i]);
		(*i)++;
	}
	return (*new_str);
}

char	*do_expand_quotes(t_data *data, char *new_str, int *i)
{
	int		k;
	char	c;
	char	*str;

	str = data->exp.str_expand;
	c = str[*i];
	(*i)++;
	k = 0;
	while (str[*i])
	{
		if (str[*i] == c)
			break ;
		k = deux_count_char(str, c, *i);
		if (*i == k && ((str[*i] != c && str[*i] == '\'')
				|| (str[*i] != c && str[*i] == '\"')))
			break ;
		new_str = look_for_sign(data, &new_str, c, i);
	}
	if (str[*i] == c)
		(*i)++;
	return (new_str);
}
