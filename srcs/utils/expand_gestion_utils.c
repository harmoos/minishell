/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_gestion_utils.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nleoni <nleoni@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/29 23:02:16 by nleoni            #+#    #+#             */
/*   Updated: 2025/01/09 00:59:15 by nleoni           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "utils.h"
#include "builtins.h"

void	process_stat_zero(t_data *data, char **args, char **new_args, int *i_j)
{
	int	i;
	int	j;

	i = i_j[0];
	j = i_j[1];
	new_args[j] = check_expand(data, args[i]);
	if (new_args[j][0] == '\0')
	{
		free(new_args[j]);
		i++;
	}
	else
	{
		j++;
		i++;
	}
	i_j[0] = i;
	i_j[1] = j;
}

void	handle_count_zero(t_data *data, char **args, char **new_args)
{
	int		i_j[2];

	i_j[0] = 0;
	i_j[1] = 0;
	while (args[i_j[0]])
	{
		if (data->exp.stat_char[i_j[0]] == 0)
			process_stat_zero(data, args, new_args, i_j);
		else if (data->exp.stat_char[i_j[0]] == 1)
		{
			new_args[i_j[1]] = ft_strdup(args[i_j[0]]);
			i_j[0]++;
			i_j[1]++;
		}
	}
	new_args[i_j[1]] = NULL;
	data->exp.quit = 1;
}

char	**allocate_and_expand(t_data *data, char **args, int sz, int count)
{
	char	**new_args;

	new_args = allocate_new_args(data, sz);
	if (count == 0)
	{
		handle_count_zero(data, args, new_args);
		return (new_args);
	}
	data->exp.indexes = (int *)malloc(sizeof(int) * (count + 1));
	if (!data->exp.indexes)
		panic_exit(data, errno);
	ft_bzero(data->exp.indexes, sizeof(int) * (count + 1));
	return (new_args);
}

void	handle_expansion(t_data *data, char **args, char **new_args)
{
	int		i;
	int		j;

	i = 0;
	j = 0;
	while (args[i])
	{
		if (data->exp.stat_char[i] == 0)
		{
			new_args[i] = check_expand(data, args[i]);
			if (data->exp.exp_true)
				data->exp.indexes[j++] = i;
			data->exp.exp_true = 0;
			data->exp.no_split = 0;
		}
		else
		{
			new_args[i] = ft_strdup(args[i]);
		}
		i++;
	}
	new_args[i] = NULL;
}

char	**expand_gestion(t_data *data, char **args)
{
	int		sz;
	int		count;
	char	**new_args;

	sz = ft_arrlen(args);
	check_for_index(data, args);
	count = expand_count(data, args);
	new_args = allocate_and_expand(data, args, sz, count);
	if (data->exp.quit)
	{
		free(data->exp.stat_char);
		return (new_args);
	}
	handle_expansion(data, args, new_args);
	free(data->exp.stat_char);
	return (new_args);
}
