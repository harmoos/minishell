/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nleoni <nleoni@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/09 23:21:13 by nleoni            #+#    #+#             */
/*   Updated: 2024/12/23 21:39:35 by nleoni           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "builtins.h"
#include "structs.h"
#include "utils.h"

static void	echo_espace(char **args, int i)
{
	if (args[i] && args[i + 1] != NULL && !echo_is_null(args[i]))
		printf(" ");
	else if (args[i] && args[i + 1] != NULL
		&& ((args[i][0] == '\'' && args[i][1] == '\'')
		|| (args[i][0] == '\"' && args[i][1] == '\"')))
		printf(" ");
	else
		return ;
}

static int	manage_echo_token(char **args)
{
	int	i;
	int	j;
	int	r;

	r = 0;
	j = 1;
	while (args[j])
	{
		i = 2;
		if (args[j] && args[j][0] == '-' && args[j][1] == 'n')
		{
			while (args[j][i] == 'n')
			{
				i++;
			}
			if (args[j][i] == '\0')
				r++;
			else
				break ;
		}
		else
			break ;
		j++;
	}
	return (r);
}

static int	echo_no_args(char **args)
{
	int	i;

	i = 1;
	if (!manage_echo_token(args) && args[i] == NULL)
	{
		printf("\n");
		return (1);
	}
	else if (args[i] && !manage_echo_token(args))
	{
		while (args[i] && echo_is_null(args[i]))
			i++;
		if (args[i] == NULL)
		{
			printf("\n");
			return (1);
		}
	}
	return (0);
}

static void	check_token(t_data *data, char **args, int no)
{
	int	token;
	int	i;

	token = manage_echo_token(args);
	i = 1;
	while (args[i])
	{
		if (token > 0)
		{
			token++;
			print_echo(data, args[token]);
			i = token;
			if (echo_is_null(args[i]))
				break ;
		}
		else
		{
			print_echo(data, args[i]);
			if (!no && args[i + 1] == NULL)
				printf("\n");
		}
		echo_espace(args, i);
		i++;
	}
}

void	echo(t_data *data, char **args)
{
	int	no;

	if (!args)
	{
		data->ex_stat = 0;
		return ;
	}
	no = echo_no_args(args);
	check_token(data, args, no);
	data->ex_stat = 0;
}
