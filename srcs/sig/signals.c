/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: espinto- <espinto-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/05 01:58:41 by espinto-          #+#    #+#             */
/*   Updated: 2025/01/11 23:55:14 by espinto-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "structs.h"
#include "signals.h"

int	g_sig_received = 0;

void	handle_par_sigint(int sig)
{
	write(STDOUT_FILENO, "\n", 1);
	rl_replace_line("", 0);
	rl_on_new_line();
	rl_redisplay();
	g_sig_received = sig;
}

void	handle_heredoc_sigint(int sig)
{
	g_sig_received = sig;
	close(STDIN_FILENO);
	write(STDOUT_FILENO, "\n", 1);
}

void	handle_par_wait(int sig)
{
	write(STDOUT_FILENO, "\n", 1);
	g_sig_received = sig;
}
