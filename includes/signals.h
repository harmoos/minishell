/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: espinto- <espinto-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/05 03:22:31 by espinto-          #+#    #+#             */
/*   Updated: 2025/01/11 23:56:16 by espinto-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SIGNALS_H
# define SIGNALS_H

# include "minishell.h"

extern int	g_sig_received;

void	handle_par_sigint(int sig);
void	handle_heredoc_sigint(int sig);
void	handle_par_wait(int sig);

#endif
