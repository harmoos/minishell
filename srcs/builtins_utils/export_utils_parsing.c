/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_utils_parsing.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nleoni <nleoni@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/09 19:44:05 by nleoni            #+#    #+#             */
/*   Updated: 2024/12/13 01:11:50 by nleoni           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "builtins.h"
#include "utils.h"

static char	**process_words(char **res, char *str)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (str[i])
	{
		if (str[i] == '=')
		{
			res[0] = ft_substr(str, 0, i + 1);
			j = i + 1;
			while (str[j])
				j++;
			res[1] = ft_substr(str, i + 1, j - i + 1);
			break ;
		}
		i++;
	}
	res[2] = NULL;
	return (res);
}

char	**ft_split_exp(t_data *data, char *str)
{
	char	**res;

	res = (char **)malloc(sizeof(char *) * 3);
	if (!res)
		panic_exit(data, errno);
	res = process_words(res, str);
	return (res);
}
