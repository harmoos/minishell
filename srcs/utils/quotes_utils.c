/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quotes_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nleoni <nleoni@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/26 00:13:52 by nleoni            #+#    #+#             */
/*   Updated: 2025/01/09 03:29:09 by nleoni           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "utils.h"
#include "builtins.h"

static int	skip_sign(char *str, int i)
{
	if (str[i] == '$')
	{
		i++;
		while ((str[i] >= '0' && str[i] <= '9')
			|| (str[i] >= 'a' && str[i] <= 'z')
			|| (str[i] >= 'A' && str[i] <= 'Z'))
			i++;
	}
	return (i);
}

char	*check_quotes(t_data *data, char *str)
{
	int		i;
	char	*new_str;

	i = 0;
	data->exp.c_quotes = 1;
	new_str = (char *)malloc(sizeof(char) * 3);
	if (!new_str)
		panic_exit(data, errno);
	bzero(new_str, sizeof(char) * 3);
	while (i < (int)ft_strlen(str) && str[i])
	{
		if (str[i] == '\'' || str[i] == '\"')
			i = process_quotes(data, str, new_str, i);
		else if (str[i] == '$')
			i = skip_sign(str, i) - 1;
		else
			new_str = ft_strcat_char(data, new_str, str[i]);
		i++;
	}
	return (new_str);
}

char	*last_sign(t_data *data, char *str, char **new_str, int **i)
{
	int	j;

	j = **i;
	if (str[**i] == '$')
		**i += count_chars(data, str, str[**i], **i);
	if (str[**i] == '\0')
	{
		while (str[j])
		{
			*new_str = ft_strcat_char(data, *new_str, str[j]);
			j++;
		}
	}
	return (*new_str);
}

char	*get_exp(t_data *data, char **new_str, int **i)
{
	char	*str;

	str = data->exp.str_expand;
	while ((str[**i] >= '0' && str[**i] <= '9')
		|| (str[**i] >= 'a' && str[**i] <= 'z')
		|| (str[**i] >= 'A' && str[**i] <= 'Z'))
		(**i)++;
	if (many_chars(str + **i, '*'))
		**i += many_chars(str + **i, '*');
	if (str[**i] == '\"')
		(**i)++;
	while (str[**i] != ' ' && str[**i] != '\0'
		&& str[**i] != '$' && str[**i] != '\"'
		&& str[**i] != '\'')
	{
		*new_str = ft_strcat_char(data, *new_str, str[**i]);
		(**i)++;
	}
	if (str[**i] == ' ' || str[**i] == '\"')
		(**i)++;
	if (many_chars(str + (**i), '$'))
		*new_str = last_sign(data, str, new_str, i);
	return (*new_str);
}
