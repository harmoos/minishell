/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nleoni <nleoni@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/13 00:32:10 by nleoni            #+#    #+#             */
/*   Updated: 2024/12/13 00:33:19 by nleoni           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "builtins.h"
#include "structs.h"
#include "utils.h"

int	echo_is_null(char *str)
{
	int	i;

	i = 0;
	if (str && ((str[i] == '\"' && str[i + 1] == '\"' && str[i + 2] == ' ')
			|| (str[i] == '\'' && str[i + 1] == '\'' && str[i + 2] == '\0')))
		return (1);
	if (str == NULL)
		return (1);
	return (0);
}

void	print_echo(t_data *data, char *str)
{
	int		i;
	int		len;

	(void)data;
	i = 0;
	if (echo_is_null(str) == 1)
		return ;
	i = 0;
	len = ft_strlen(str);
	while (i < len && str[i])
	{
		printf("%c", str[i]);
		i++;
	}
}
