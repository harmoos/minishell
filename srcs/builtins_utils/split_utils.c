/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   split_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nleoni <nleoni@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/26 00:28:34 by nleoni            #+#    #+#             */
/*   Updated: 2024/12/26 00:28:45 by nleoni           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "builtins.h"
#include "utils.h"

/*
*	count_char function returns the index of the next c characther
*	found in str.
*/

static int	navigate_chars(char *str, int i, int len)
{
	while (str[i] != ' ' && i < len && (i + 1) < len)
	{
		if (str[i] == '\'' || str[i] == '\"')
			i = count_char(str, str[i], i);
		if ((i + 1) < len && str[i] != ' ')
			i++;
		if ((i + 1) < len && str[i + 1] == '\0')
			i++;
	}
	return (i);
}

int	count_char(char *str, char c, int i)
{
	int	len;

	len = ft_strlen(str);
	if (i < len && str[i])
	{
		i++;
		while (i < len && str[i] != c)
			i++;
		if (i < len && (i + 1) < len)
			i++;
		if (i < len && str[i] != ' ' && (i + 1) < len)
			i = navigate_chars(str, i, len);
		if (str[i] == ' ')
			i--;
	}
	return (i);
}
