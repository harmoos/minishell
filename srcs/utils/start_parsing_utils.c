/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   start_parsing_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nleoni <nleoni@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/08 22:17:13 by nleoni            #+#    #+#             */
/*   Updated: 2025/01/09 01:00:15 by nleoni           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "utils.h"
#include "builtins.h"

char	**process_expansion(t_data *data, char **base, char **cur, int index)
{
	char	**split;
	char	**result;

	split = ft_split(base[data->exp.indexes[index]], ' ');
	result = ft_arrinsert(data, cur, split, data->exp.indexes[index]);
	free_double_arr(&split);
	return (result);
}

char	**process_exp_loop(t_data *data, char **tmp, char **res)
{
	int	i;

	i = 0;
	while (data->exp.exp_count > 0)
	{
		if (tmp == NULL)
			tmp = process_expansion(data, res, res, i);
		else if (res == NULL)
		{
			res = process_expansion(data, tmp, tmp, i);
			free_double_arr(&tmp);
		}
		if (tmp)
			free_double_arr(&res);
		if (res)
			free_double_arr(&tmp);
		i++;
		data->exp.exp_count--;
	}
	if (res != NULL)
		return (res);
	if (tmp != NULL)
		return (tmp);
	return (NULL);
}

char	**expand_expand(t_data *data, char **args)
{
	char	**tmp;
	char	**res;

	tmp = NULL;
	res = cpy_to_arr(data, args);
	res = process_exp_loop(data, tmp, res);
	if (tmp)
		return (tmp);
	if (res)
		return (res);
	return (args);
}
