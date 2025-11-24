/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nleoni <nleoni@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/15 00:05:16 by nleoni            #+#    #+#             */
/*   Updated: 2025/01/14 18:36:08 by espinto-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "builtins.h"
#include "structs.h"
#include "utils.h"

static int	manage_count_expand_quotes(t_data *data, char *str, int *i)
{
	int		len;
	char	*exp;

	exp = expand(data, str, *i);
	len = (int)ft_strlen(exp) + (int)ft_strlen(str);
	(*i)++;
	while ((str[*i] >= '0' && str[*i] <= '9')
		|| (str[*i] >= 'a' && str[*i] <= 'z')
		|| (str[*i] >= 'A' && str[*i] <= 'Z'))
		(*i)++;
	while (str[*i] != ' ' && str[*i] != '\0' && str[*i] != '\''
		&& str[*i] != '\"' && str[*i] != '$')
	{
		len++;
		(*i)++;
	}
	free(exp);
	exp = NULL;
	return (len);
}

static int	count_expand_quotes(t_data *data, char *str, char c, int *i)
{
	int	len;
	int	str_len;

	len = 0;
	str_len = ft_strlen(str);
	while (*i < str_len && str[*i])
	{
		if (str[*i] == c)
		{
			len += *i + 1;
			break ;
		}
		if (str[*i] == '$' && c != '\'')
			len += manage_count_expand_quotes(data, str, i);
		if (str[*i] != c)
		{
			len++;
			(*i)++;
		}
		if (*i < str_len && str[*i] != '$' && str[*i] != c)
			(*i)++;
	}
	if (*i < str_len && str[*i] == c)
		(*i)++;
	return (len);
}

static int	manage_count_expand(t_data *data, char *str, int *i, int *len)
{
	char	*exp;

	exp = expand(data, str, *i);
	if (exp)
	{
		*len += (int)ft_strlen(exp);
		free(exp);
		exp = NULL;
	}
	(*i)++;
	while ((str[*i] >= '0' && str[*i] <= '9')
		|| (str[*i] >= 'a' && str[*i] <= 'z')
		|| (str[*i] >= 'A' && str[*i] <= 'Z'))
		(*i)++;
	while (str[*i] != ' ' && str[*i] != '\0' && str[*i] != '$')
	{
		(*len)++;
		(*i)++;
	}
	if (str[*i] == ' ')
		(*i)++;
	return (*len);
}

int	count_expand(t_data *data, char *str)
{
	int		i;
	int		len;
	int		str_len;

	i = 0;
	len = 0;
	str_len = ft_strlen(str);
	while (i < str_len && str[i])
	{
		if (str[i] == '$')
			len += manage_count_expand(data, str, &i, &len);
		else if (str[i] == '\'' || str[i] == '\"')
		{
			i++;
			len += count_expand_quotes(data, str, str[i - 1], &i);
		}
		else if (str[i] != '\0')
		{
			len++;
			i++;
		}
	}
	return (len);
}
