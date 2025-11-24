/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   start_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nleoni <nleoni@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/29 22:50:12 by nleoni            #+#    #+#             */
/*   Updated: 2025/01/12 00:16:50 by nleoni           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "utils.h"
#include "builtins.h"

char	**do_parsing(t_data *data, char **args, char **new_args, int sz)
{
	int		i;
	char	**new_tab;

	i = 0;
	new_tab = NULL;
	while (i < sz && args[i])
	{
		if (check_wildcard(new_args[i], args[i]))
		{
			data->exp.j_pars = i;
			data->exp.sz_pars = sz;
			new_tab = process_w(data, new_args, new_tab);
		}
		i++;
	}
	data->exp.j_pars = 0;
	data->exp.sz_pars = 0;
	return (final_parsing(data, new_args, new_tab));
}

static void	handle_dollar_case(char **args, int *i, int *j)
{
	while ((args[*i][*j] >= '0' && args[*i][*j] <= '9')
			|| (args[*i][*j] >= 'a' && args[*i][*j] <= 'z')
			|| (args[*i][*j] >= 'A' && args[*i][*j] <= 'Z'))
		(*j)++;
	if (args[*i][*j] == '$' && args[*i][*j + 1] != '\0')
		(*i)++;
}

void	check_for_index(t_data *data, char **args)
{
	int		i;
	int		j;
	int		count;

	count = ft_arrlen(args) + 1;
	data->exp.stat_char = (int *)malloc(sizeof(int) * count);
	if (!data->exp.stat_char)
		panic_exit(data, errno);
	ft_bzero(data->exp.stat_char, sizeof(int) * count);
	i = 0;
	while (i < (ft_arrlen(args) - 1) && args[i])
	{
		j = 0;
		while (i < (ft_arrlen(args) - 1)
			&& (j < (int)ft_strlen(args[i])) && args[i][j])
		{
			if (args[i][j] == '$' && args[i][j + 1] != '\0')
				handle_dollar_case(args, &i, &j);
			else if (args[i][j] == '$' && args[i][j + 1] == '\0')
				data->exp.stat_char[i] = 1;
			j++;
		}
		i++;
	}
}

char	**allocate_new_args(t_data *data, int sz)
{
	char	**new_args;

	new_args = (char **)malloc(sizeof(char *) * (sz + 1));
	if (!new_args)
		panic_exit(data, errno);
	return (new_args);
}
