/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_gestion.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nleoni <nleoni@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/18 23:08:21 by nleoni            #+#    #+#             */
/*   Updated: 2025/01/09 03:27:22 by nleoni           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "utils.h"
#include "builtins.h"

int	process_quotes(t_data *data, char *str, char *new_str, int i)
{
	char	c;

	c = str[i];
	i++;
	while (str[i] != c)
	{
		new_str = ft_strcat_char(data, new_str, str[i]);
		i++;
	}
	return (i);
}

void	expand_count_util(t_data *data, int *count)
{
	if (data->exp.exp_true)
		(*count)++;
	data->exp.exp_true = 0;
	data->exp.no_split = 0;
}

static void	process_args(t_data *data, char **args, char **tmp, int *count)
{
	int	i;

	i = 0;
	while (args[i])
	{
		if (i < ft_arrlen(args) && data->exp.stat_char[i] == 0)
		{
			tmp[i] = check_expand(data, args[i]);
			expand_count_util(data, count);
		}
		else
			tmp[i] = ft_strdup(args[i]);
		i++;
	}
	tmp[i] = NULL;
}

int	expand_count(t_data *data, char **args)
{
	int		sz;
	int		count;
	char	**tmp;

	sz = ft_arrlen(args);
	tmp = (char **)malloc(sizeof(char *) * (sz + 1));
	if (!tmp)
		panic_exit(data, errno);
	count = 0;
	process_args(data, args, tmp, &count);
	free_double_arr(&tmp);
	data->exp.exp_count = count;
	return (count);
}

char	**cpy_to_arr(t_data *data, char **args)
{
	int		i;
	int		size;
	char	**res;

	size = ft_arrlen(args);
	res = (char **)malloc(sizeof(char *) * (size + 1));
	if (!res)
		panic_exit(data, errno);
	i = 0;
	while (args[i])
	{
		res[i] = ft_strdup(args[i]);
		i++;
	}
	res[i] = NULL;
	return (res);
}
