/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   char_gestion.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nleoni <nleoni@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/13 01:12:46 by nleoni            #+#    #+#             */
/*   Updated: 2024/12/13 01:28:40 by nleoni           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "builtins.h"

int	is_char(char c, char d, int flag)
{
	if (flag == 1)
	{
		if ((c == '<' && d != '<')
			|| (c == '>' && d != '>')
			|| (c == '|' && d != '|')
			|| c == '(' || c == ')')
			return (1);
	}
	if (flag == 2)
	{
		if ((c == '&' && d == '&')
			|| (c == '|' && d == '|')
			|| (c == '<' && d == '<')
			|| (c == '>' && d == '>'))
			return (1);
	}
	return (0);
}

int	parse_quotes(char *str)
{
	int		i;
	char	c;

	i = 0;
	while (str[i])
	{
		if (str[i] == '\'' || str[i] == '\"')
		{
			c = str[i];
			i++;
			while (str[i] && str[i] != c)
				i++;
			if (!str[i])
			{
				printf("error: error parse quotes\n");
				return (1);
			}
		}
		i++;
	}
	return (0);
}
