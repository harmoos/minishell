/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exp_exit_stat.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nleoni <nleoni@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/17 22:14:53 by nleoni            #+#    #+#             */
/*   Updated: 2024/12/29 23:00:39 by nleoni           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "builtins.h"
#include "structs.h"
#include "utils.h"

static int	calcul_malloc(t_data *data, char *arg)
{
	int	st_len;
	int	total_len;

	st_len = ft_strlen(data->exp.status);
	total_len = (int)ft_strlen(arg) - 1 + st_len;
	return (total_len);
}

static int	replace_status(t_data *data, char **arg, char **res, int j)
{
	int	total_len;

	total_len = calcul_malloc(data, *arg);
	ft_strlcpy(*res, *arg, j + 1);
	ft_strlcat(*res, data->exp.status, total_len);
	ft_strlcat(*res, *arg + j + 2, total_len);
	free(*arg);
	*arg = ft_strdup(*res);
	free(*res);
	j += ft_strlen(data->exp.status);
	return (j);
}

static char	*create_res(t_data *data, char **args, char **res, int *i)
{
	int	j;
	int	total_len;

	j = 0;
	while (j < (int)ft_strlen(args[*i]) && args[*i][j])
	{
		if (args[*i][j] == '\'')
			j = count_char(args[*i], args[*i][j], j);
		else if (args[*i][j] == '$' && args[*i][j + 1] == '?')
		{
			total_len = calcul_malloc(data, args[*i]);
			*res = (char *)malloc(sizeof(char) * total_len);
			if (!*res)
				panic_exit(data, errno);
			j = replace_status(data, &args[*i], res, j);
		}
		else
			j++;
	}
	return (*res);
}

char	**do_exit_status(t_data *data, char **args)
{
	int		i;
	char	*res;

	data->exp.status = ft_itoa(data->ex_stat);
	i = 0;
	res = NULL;
	while (args[i])
	{
		res = create_res(data, args, &res, &i);
		i++;
	}
	free(data->exp.status);
	return (args);
}
