/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_tokens.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: espinto- <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/10 23:08:05 by espinto-          #+#    #+#             */
/*   Updated: 2025/01/07 20:26:23 by espinto-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "structs.h"

static int	found_subshell(char **tokens, t_token *tok, int pos)
{
	while (pos >= 0)
	{
		if (ft_strcmp(tokens[pos], ")") == MATCH)
		{
			tok->prnthsis++;
			tok->type = SUBSHELL;
		}
		else if (ft_strcmp(tokens[pos], "(") == MATCH)
			tok->prnthsis--;
		pos--;
	}
	if (tok->type == SUBSHELL && tok->prnthsis == 0)
	{
		return (true);
	}
	return (false);
}

static int	found_logops(char **tokens, t_token *tok, int pos)
{
	while (pos >= 0 && (int)tok->type == -1)
	{
		if (ft_strcmp(tokens[pos], ")") == MATCH)
			tok->prnthsis++;
		else if (ft_strcmp(tokens[pos], "(") == MATCH)
			tok->prnthsis--;
		else if (ft_strcmp(tokens[pos], "&&") == MATCH && tok->prnthsis == 0)
			tok->type = LOG_AND;
		else if (ft_strcmp(tokens[pos], "||") == MATCH && tok->prnthsis == 0)
			tok->type = LOG_OR;
		if ((int)tok->type == -1)
			pos--;
	}
	if ((int)tok->type == -1)
		return (false);
	else
	{
		tok->pos = pos;
		return (true);
	}
}

static int	found_pipe(char **tokens, t_token *tok, int pos)
{
	while (pos >= 0 && (int)tok->type == -1)
	{
		if (ft_strcmp(tokens[pos], ")") == MATCH)
			tok->prnthsis++;
		else if (ft_strcmp(tokens[pos], "(") == MATCH)
			tok->prnthsis--;
		else if (ft_strcmp(tokens[pos], "|") == MATCH
			&& tok->prnthsis == 0)
			tok->type = PIPE;
		if ((int)tok->type == -1)
			pos--;
	}
	if ((int)tok->type == -1)
		return (false);
	else
	{
		tok->pos = pos;
		return (true);
	}
}

static int	found_redir(char **tokens, t_token *tok, int pos)
{
	while (pos >= 0 && (int)tok->type == -1)
	{
		if (ft_strcmp(tokens[pos], ")") == MATCH)
			tok->prnthsis++;
		else if (ft_strcmp(tokens[pos], "(") == MATCH)
			tok->prnthsis--;
		else if (ft_strcmp(tokens[pos], "<<") == MATCH && tok->prnthsis == 0)
			tok->type = HERE_DOC;
		else if ((ft_strcmp(tokens[pos], "<") == MATCH
				|| ft_strcmp(tokens[pos], ">") == MATCH
				|| ft_strcmp(tokens[pos], ">>") == MATCH)
			&& tok->prnthsis == 0)
			tok->type = REDIR;
		if ((int)tok->type == -1)
			pos--;
	}
	if ((int)tok->type == -1)
		return (false);
	else
	{
		tok->pos = pos;
		return (true);
	}
}

int	peek_regressive(char **tokens, t_pars *pars, int pos)
{
	pars->tok.pos = pos;
	pars->tok.prnthsis = 0;
	pars->tok.type = -1;
	if (found_logops(tokens, &pars->tok, pos))
		return (true);
	else if (found_pipe(tokens, &pars->tok, pos))
		return (true);
	else if (found_redir(tokens, &pars->tok, pos))
		return (true);
	else if (found_subshell(tokens, &pars->tok, pos))
		return (true);
	else
		pars->tok.type = EXEC;
	return (false);
}
