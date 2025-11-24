/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_parsing.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nleoni <nleoni@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/09 19:43:38 by nleoni            #+#    #+#             */
/*   Updated: 2024/12/23 21:32:40 by nleoni           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "builtins.h"
#include "utils.h"

int	check_chars(char *str)
{
	int	i;

	i = 0;
	if ((str[i] >= 'a' && str[i] <= 'z') || (str[i] >= 'A' && str[i] <= 'Z')
		|| str[i] == '_' || str[i] == '$')
	{
		while (str[i])
		{
			if ((str[i] >= '0' && str[i] <= '9')
				|| (str[i] >= 'A' && str[i] <= 'Z')
				|| (str[i] >= 'a' && str[i] <= 'z') || str[i] == '\''
				|| str[i] == '\"' || str[i] == '='
				|| str[i] == '_' || str[i] == '$')
				i++;
			else
				return (1);
		}
	}
	else
		return (1);
	return (0);
}

static int	check_validity(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == '=')
		{
			if (ft_strlen(str) > 1)
				return (0);
			else
				return (1);
		}
		i++;
	}
	return (1);
}

char	**load_exp_parsing_util(t_data *data, char *str, char **args)
{
	args = ft_split_exp(data, str);
	if (args == NULL)
		return (NULL);
	if (check_chars(args[0]))
	{
		err_message("minishell: export: `");
		err_message(str);
		err_message("’: not a valid identifier\n");
		data->ex_stat = 1;
		free_double_arr(&args);
		return (NULL);
	}
	return (args);
}

char	**load_exp_parsing(t_data *data, char *str)
{
	char	**args;

	args = NULL;
	if (!str)
		return (NULL);
	if (!check_validity(str))
	{
		args = load_exp_parsing_util(data, str, args);
	}
	else
	{
		if (check_chars(str))
		{
			err_message("minishell: export: `");
			err_message(str);
			err_message("’: not a valid identifier\n");
			data->ex_stat = 1;
			return (NULL);
		}
		else
			return (NULL);
	}
	return (args);
}
