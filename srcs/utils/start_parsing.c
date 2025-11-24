/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   start_parsing.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nleoni <nleoni@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/18 23:22:39 by nleoni            #+#    #+#             */
/*   Updated: 2025/01/09 00:58:41 by nleoni           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "utils.h"
#include "builtins.h"

char	**finalize_parsing(t_data *data, char **args, char **new_args, int sz)
{
	char	**tmp;
	char	**wild;

	tmp = expand_expand(data, new_args);
	wild = do_parsing(data, new_args, tmp, sz);
	data->exp.c_quotes = 0;
	free_double_arr(&args);
	free(data->exp.indexes);
	free_double_arr(&new_args);
	return (wild);
}

char	**start_parsing_init(t_data *data, char **args, char ***new_args)
{
	int	i;

	args = do_exit_status(data, args);
	*new_args = expand_gestion(data, args);
	i = 0;
	while (i < ft_arrlen(*new_args) && (*new_args)[i] == NULL)
		i++;
	if ((*new_args)[i] == NULL)
	{
		free_double_arr(&args);
		free_double_arr(new_args);
		return (NULL);
	}
	return (args);
}

char	**start_parsing(t_data *data, char **args)
{
	int		sz;
	char	**new_args;
	char	**wild;

	args = start_parsing_init(data, args, &new_args);
	if (!args)
		return (NULL);
	sz = ft_arrlen(new_args);
	if (data->exp.quit == 1)
	{
		wild = do_parsing(data, args, new_args, sz);
		data->exp.c_quotes = 0;
		data->exp.quit = 0;
		free_double_arr(&args);
		return (wild);
	}
	wild = finalize_parsing(data, args, new_args, sz);
	return (wild);
}
