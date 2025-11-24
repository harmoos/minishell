/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_error.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: espinto- <espinto-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/05 02:46:05 by espinto-          #+#    #+#             */
/*   Updated: 2024/12/05 19:23:57 by espinto-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "utils.h"

static bool	is_special(char *token, bool redir)
{
	if (redir == false)
	{
		if (ft_strcmp(token, "||") == 0)
			return (true);
		if (ft_strcmp(token, "|") == 0)
			return (true);
		if (ft_strcmp(token, "&&") == 0)
			return (true);
		else
			return (false);
	}
	else
	{
		if (ft_strcmp(token, "<<") == 0)
			return (true);
		if (ft_strcmp(token, "<") == 0)
			return (true);
		if (ft_strcmp(token, ">>") == 0)
			return (true);
		if (ft_strcmp(token, ">") == 0)
			return (true);
		else
			return (false);
	}
}

static int	check_multiples(char **tokens)
{
	int	i;
	int	size;

	size = ft_arrlen(tokens);
	i = 0;
	while (i < size - 1)
	{
		if ((is_special(tokens[i], false) && is_special(tokens[i + 1], false))
			|| (is_special(tokens[i], true) && is_special(tokens[i + 1], true)))
		{
			err_message("minishell: syntax error near '");
			err_message(tokens[i]);
			err_message("'\n");
			return (EXIT_FAILURE);
		}
		i++;
	}
	return (EXIT_SUCCESS);
}

static int	check_logic_pos(char *token, bool redir)
{
	if (redir == false)
	{
		if (is_special(token, false))
		{
			err_message("minishell: syntax error near '");
			err_message(token);
			err_message("'\n");
			return (EXIT_FAILURE);
		}
	}
	else if (redir == true)
	{
		if (is_special(token, true))
		{
			err_message("minishell: syntax error near '");
			err_message(token);
			err_message("'\n");
			return (EXIT_FAILURE);
		}
	}
	return (EXIT_SUCCESS);
}

static int	check_forbidden(char **tokens)
{
	int	i;

	i = 0;
	while (tokens[i])
	{
		if (ft_strcmp(tokens[i], "&") == 0)
		{
			err_message("minishell: forbidden token '&'\n");
			return (EXIT_FAILURE);
		}
		i++;
	}
	return (EXIT_SUCCESS);
}

int	token_error(t_data *data, char **tokens)
{
	if (check_logic_pos(tokens[0], false))
	{
		data->ex_stat = 2;
		return (EXIT_FAILURE);
	}
	if (check_logic_pos(tokens[ft_arrlen(tokens) - 1], false)
		|| check_logic_pos(tokens[ft_arrlen(tokens) - 1], true))
	{
		data->ex_stat = 2;
		return (EXIT_FAILURE);
	}
	if (check_multiples(tokens))
	{
		data->ex_stat = 2;
		return (EXIT_FAILURE);
	}
	if (check_forbidden(tokens))
	{
		data->ex_stat = 2;
		return (EXIT_FAILURE);
	}
	return (EXIT_SUCCESS);
}
