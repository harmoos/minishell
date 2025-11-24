/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: espinto- <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/10 23:34:53 by espinto-          #+#    #+#             */
/*   Updated: 2024/12/05 03:38:45 by espinto-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSING_H
# define PARSING_H

# include "structs.h"

/*					in parse_tokens.c										*/
int	peek_regressive(char **tokens, t_pars *pars, int pos);

/*					in parse_tokens_redir.c									*/
int	found_subshell(char **tokens, t_token *tok, int pos);

/*					in parse_tokens_helper.c								*/
int	count_pipes(char **tokens, int pos);

/*		token_error.c														*/
int	token_error(t_data *data, char **tokens);

#endif
