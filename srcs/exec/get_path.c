/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_path.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nleoni <nleoni@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/22 16:28:59 by espinto-          #+#    #+#             */
/*   Updated: 2025/01/11 20:44:21 by nleoni           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "utils.h"

static char	*reformat_path(t_data *data, char *str, char **array)
{
	int		len;
	int		i;
	int		j;
	char	*new;

	len = ft_strlen(str) - 5;
	new = malloc(sizeof(*new) * (len + 1));
	if (new == NULL)
	{
		free_double_arr(&array);
		panic_exit(data, errno);
	}
	i = 0;
	j = 0;
	while (str[i + 5])
	{
		new[j] = str[i + 5];
		i++;
		j++;
	}
	new[j] = '\0';
	free(str);
	return (new);
}

char	**get_path(t_data *data)
{
	char	**path_env;
	int		i;

	i = 0;
	while (data->env_tab[i] && ft_strnstr(data->env_tab[i], "PATH=", 5) == NULL)
		i++;
	if (data->env_tab[i] == NULL)
		path_env = NULL;
	else
	{
		path_env = ft_split(data->env_tab[i], ':');
		if (path_env == NULL)
			panic_exit(data, errno);
		path_env[0] = reformat_path(data, path_env[0], path_env);
	}
	return (path_env);
}
