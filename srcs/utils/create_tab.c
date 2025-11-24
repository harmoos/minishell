/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_tab.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nleoni <nleoni@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/18 23:07:00 by nleoni            #+#    #+#             */
/*   Updated: 2025/01/08 01:36:25 by espinto-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "utils.h"
#include "builtins.h"

char	**create_tab(t_data *data, char **args, int i)
{
	char	**tab;
	char	**res;

	tab = wildcard_init(data, args[i]);
	res = ft_arrinsert(data, args, tab, i);
	free_double_arr(&tab);
	return (res);
}

char	*create_tmp(t_data *data, char *new, int a)
{
	char	*tmp;

	if (a == 1)
	{
		if ((!data->exp.c_quotes) == 0)
			tmp = check_quotes(data, new);
		else
			tmp = ft_strdup(new);
		free(new);
		new = ft_strdup(tmp);
		free(tmp);
		tmp = NULL;
		return (new);
	}
	if (a == 2)
	{
		if (data->exp.c_quotes == 0)
			tmp = check_quotes(data, new);
		else
			tmp = ft_strdup(new);
		return (new);
	}
	return (new);
}

char	**final_parsing(t_data *data, char **new_args, char **new_tab)
{
	if (new_tab)
	{
		new_tab[0] = create_tmp(data, new_tab[0], 1);
		if (new_args)
			free_double_arr(&new_args);
		return (new_tab);
	}
	else
	{
		new_args[0] = create_tmp(data, new_args[0], 1);
		return (new_args);
	}
	return (NULL);
}

char	**process_w(t_data *data, char **args, char **new_tab)
{
	int		j;
	int		k;
	char	**tmp_arr;

	if (new_tab == NULL)
		new_tab = create_tab(data, args, data->exp.j_pars);
	else
	{
		j = data->exp.sz_pars - data->exp.j_pars;
		data->exp.sz_pars = ft_arrlen(new_tab);
		k = data->exp.sz_pars - j;
		tmp_arr = create_tab(data, new_tab, k);
		free_double_arr(&new_tab);
		new_tab = cpy_to_arr(data, tmp_arr);
		free_double_arr(&tmp_arr);
	}
	return (new_tab);
}
