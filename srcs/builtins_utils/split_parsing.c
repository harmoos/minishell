/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   split_parsing.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nleoni <nleoni@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/08 02:59:31 by nleoni            #+#    #+#             */
/*   Updated: 2024/12/26 00:30:11 by nleoni           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "builtins.h"
#include "utils.h"

/*
*	count_word function is used for counting how many char * will be used in the
*	new double pointer for ft_split_quotes. It considers all the limiters,
*	operators
*	and theirs uses for counting it. It returns an int with the counted number.
*/

static int	process_token(char *str, int len, int i, int *sz)
{
	if (i < len && (str[i] == '\'' || str[i] == '\"'))
	{
		if (i > 0 && str[i - 1] == ' ')
			(*sz)++;
		i = count_char(str, str[i], i);
		i++;
	}
	if (i < len && (str[i] == '(' || str[i] == ')'))
	{
		(*sz)++;
		i++;
	}
	if (i < len && str[i] != ' ')
	{
		i = check_word(str, i, len);
		(*sz)++;
	}
	return (i);
}

static int	count_words(char *str, int len)
{
	int	i;
	int	sz;

	i = 0;
	sz = 0;
	while (i < len && str[i])
	{
		while (i < len && str[i] == ' ')
			i++;
		i = process_token(str, len, i, &sz);
		while (i < len && (str[i] != ' ' && str[i] != '('
				&& str[i] != ')' && str[i] != '\'' && str[i] != '\"'))
			i++;
	}
	return (sz);
}

static char	*process_substring(char *str, int i, int len)
{
	int		j;
	char	*res;

	j = i;
	if (str[i] == '\'' || str[i] == '\"')
	{
		i = count_char(str, str[i], i);
	}
	else if (str[i] == '(' || str[i] == ')')
		i++;
	else
		i = check_word(str, i, len);
	if (str[i] == '\'' || str[i] == '\"')
		i++;
	if (str[i] != ' ' && str[i] != '\0')
		res = ft_substr(str, j, i - j + 1);
	else
		res = ft_substr(str, j, i - j);
	return (res);
}

static char	**fill_result_array(char **res, char *str, int len)
{
	int	i;
	int	k;

	i = 0;
	k = 0;
	while (str[i])
	{
		while (str[i] && (str[i] == ' '))
			i++;
		if (str[i])
		{
			res[k] = process_substring(str, i, len);
			i += ft_strlen(res[k]);
			k++;
		}
	}
	res[k] = NULL;
	return (res);
}

char	**ft_split_quotes(t_data *data, char *str)
{
	int		sz;
	int		len;
	char	**res;

	len = (int)ft_strlen(str);
	sz = count_words(str, len);
	sz++;
	res = (char **)malloc(sizeof(char *) * (sz + 1));
	if (!res)
		panic_exit(data, errno);
	res = fill_result_array(res, str, len);
	return (res);
}
