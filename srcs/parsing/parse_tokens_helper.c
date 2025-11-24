/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_tokens_helper.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: espinto- <espinto-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/14 18:58:40 by espinto-          #+#    #+#             */
/*   Updated: 2024/11/18 00:29:47 by espinto-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	count_pipes(char **tokens, int pos)
{
	int	count;

	count = 0;
	while (pos >= 0)
	{
		if (ft_strcmp(tokens[pos], "|") == MATCH)
			count++;
		pos--;
	}
	return (count);
}
