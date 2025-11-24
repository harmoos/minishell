/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   last_check.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nleoni <nleoni@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/28 21:56:40 by nleoni            #+#    #+#             */
/*   Updated: 2024/12/29 21:24:00 by nleoni           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "builtins.h"
#include "structs.h"
#include "utils.h"

int	one_sign(char *str)
{
	int		i;
	char	c;

	i = 0;
	if (str[i] == '$')
		i += count_chars(NULL, str, str[i], i);
	if (str[i] == '\0')
		return (1);
	while (i < (int)ft_strlen(str) && str[i])
	{
		if (str[i] == '\"' || str[i] == '\"')
		{
			c = str[i];
			i++;
			if (str[i] == '$')
				i += count_chars(NULL, str, str[i], i);
			if (str[i] == c)
				return (1);
		}
		i++;
	}
	return (0);
}

int	last_check(char *str, char *new_str)
{
	int	i;

	i = 0;
	if (one_sign(str) || one_sign(new_str))
		return (0);
	while (str[i])
	{
		if (str[i] == '$')
			break ;
		i++;
	}
	if (i != 0 && str[i - 1] == '\'')
		return (0);
	i = 0;
	if (new_str[0] == '$')
	{
		i++;
		while ((new_str[i] >= '0' && new_str[i] <= '9')
			|| (new_str[i] >= 'a' && new_str[i] <= 'z')
			|| (new_str[i] >= 'A' && new_str[i] <= 'Z'))
			i++;
		if (new_str[i] == '\0')
			return (1);
	}
	return (0);
}

char	**check_for_null(t_data *data, char **args)
{
	int		i;
	int		j;
	int		count;
	char	**new_args;

	i = 0;
	while (args[i] && args[i][0] == '\0')
		i++;
	if (!args[i])
		return (NULL);
	if (i == 0)
		return (args);
	j = 0;
	count = ft_arrlen(args) - i;
	new_args = (char **)malloc(sizeof(char *) * (count + 1));
	if (!new_args)
		panic_exit(data, errno);
	while (args[i])
	{
		new_args[j] = args[i];
		j++;
		i++;
	}
	new_args[j] = NULL;
	return (new_args);
}

int	is_not_to_exp(char *old_str)
{
	int		i;
	char	c;

	i = 0;
	while (old_str[i])
	{
		if (old_str[i] == '\'' || old_str[i] == '\"')
		{
			c = old_str[i];
			i++;
			while (old_str[i] != c)
			{
				if (old_str[i] == '*')
					return (1);
				i++;
			}
		}
		i++;
	}
	return (0);
}
