/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   arr_gestion.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nleoni <nleoni@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/13 01:33:54 by nleoni            #+#    #+#             */
/*   Updated: 2025/01/14 18:32:03 by espinto-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "builtins.h"
#include "structs.h"
#include "utils.h"

int	print_sign(char *str, int i)
{
	char	c;
	int		sz;

	i--;
	c = str[i];
	i++;
	sz = i;
	while (str[sz] && str[sz] != c)
		sz++;
	if (str[0] == c && str[sz] == c)
	{
		while (str[i] == '$')
			i++;
		if (str[i] == c)
			return (1);
	}
	return (0);
}

int	many_chars(char *str, char c)
{
	int	i;

	i = 0;
	if (!str)
		return (-1);
	while (str[i] == c)
	{
		i++;
	}
	if (str[i] == '\0')
		return (i);
	return (0);
}

static char	**finish_insert(t_data *data, char **new, int *indx, int *i)
{
	while (data->exp.insert_b[*indx])
	{
		new[*i] = ft_strdup(data->exp.insert_b[*indx]);
		if (new[*i] == NULL)
			panic_exit(data, errno);
		(*i)++;
		(*indx)++;
	}
	new[*i] = NULL;
	return (new);
}

static char	**start_insert(t_data *data, int *i, int *indx)
{
	int		size;
	char	**new;

	size = ft_arrlen(data->exp.insert_b) - 1 + ft_arrlen(data->exp.insert_in);
	new = malloc((size + 1) * sizeof(new));
	if (new == NULL)
		panic_exit(data, errno);
	*i = 0;
	while (*i < *indx)
	{
		new[*i] = ft_strdup(data->exp.insert_b[*i]);
		if (new[*i] == NULL)
		{
			free_double_arr(&new);
			panic_exit(data, errno);
		}
		(*i)++;
	}
	return (new);
}

char	**ft_arrinsert(t_data *data, char **big, char **in, int indx)
{
	char	**new;
	int		i;
	int		j;

	data->exp.insert_b = big;
	data->exp.insert_in = in;
	new = start_insert(data, &i, &indx);
	j = 0;
	while (data->exp.insert_in[j])
	{
		new[i] = ft_strdup(data->exp.insert_in[j]);
		if (new[i] == NULL)
		{
			free_double_arr(&new);
			panic_exit(data, errno);
		}
		i++;
		j++;
	}
	indx++;
	new = finish_insert(data, new, &indx, &i);
	return (new);
}
