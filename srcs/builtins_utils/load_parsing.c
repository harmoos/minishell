/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   load_parsing.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nleoni <nleoni@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/08 02:55:00 by nleoni            #+#    #+#             */
/*   Updated: 2024/12/13 01:28:20 by nleoni           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "structs.h"
#include "builtins.h"
#include "utils.h"
#include "parsing.h"

static void	check_flag(char *str, int *flag, int *i)
{
	if (str[*i] == ')')
		(*flag)--;
	(*i)++;
}

static void	flag_gestion(char *str, int *i, int *flag)
{
	while (str[*i] && *flag)
	{
		if (str[*i] == '\'' || str[*i] == '\"')
			*i = find_char(str, str[*i], *i);
		if (str[*i] == '(')
			(*flag)++;
		if (str[*i] == ')')
			(*flag)--;
		(*i)++;
	}
}

/*
*	check_parenthesis function is based on a flag incremented by a (
*	and dicremented by a ) considering the quotes in or out the parenthesis.
*
*	-----	aceita caso como echo ()()()()()))))((((( -> a verificar	-----
*/

static int	check_parenthesis(char *str, int len)
{
	int	i;
	int	flag;

	i = 0;
	flag = 0;
	while (i < len && str[i])
	{
		if (str[i] == '\'' || str[i] == '\"')
			i = find_char(str, str[i], i);
		else if (str[i] == '(')
		{
			flag++;
			i++;
			flag_gestion(str, &i, &flag);
		}
		else if (str[i] == ')')
			check_flag(str, &flag, &i);
		else
			i++;
	}
	return (flag);
}

static int	parse_parenthesis(char *str, int len)
{
	int	flag;

	flag = check_parenthesis(str, len);
	if (flag > 0 || flag < 0)
	{
		printf("error: error parenthesis\n");
		return (1);
	}
	else if (flag == 0)
		return (0);
	return (0);
}

int	load_parsing(t_data *data)
{
	int		len;
	char	*new;

	if (data->line == NULL)
		return (EXIT_FAILURE);
	len = ft_strlen(data->line);
	if (parse_quotes(data->line))
		return (EXIT_FAILURE);
	if (parse_parenthesis(data->line, len))
		return (EXIT_FAILURE);
	new = check_spaces(data, data->line);
	free(data->line);
	data->line = NULL;
	data->args = ft_split_quotes(data, new);
	if ((data->args && data->args[0] && token_error(data, data->args)))
	{
		free(new);
		new = NULL;
		return (EXIT_FAILURE);
	}
	free(new);
	new = NULL;
	return (EXIT_SUCCESS);
}
