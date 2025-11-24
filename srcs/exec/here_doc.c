/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   here_doc.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nleoni <nleoni@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/16 00:09:11 by espinto-          #+#    #+#             */
/*   Updated: 2025/01/14 01:26:33 by nleoni           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "structs.h"
#include "exec.h"
#include "utils.h"
#include "signals.h"
#include "builtins.h"

static void	gen_rand_fname(t_data *data)
{
	unsigned char	buff[TMP_NAME_LEN + 1];
	int				fd;

	ft_memset(&buff, 0, 12);
	fd = open("/dev/urandom", O_RDONLY);
	if (fd == -1)
		panic_exit(data, errno);
	if (read(fd, buff, TMP_NAME_LEN) == -1)
		panic_exit(data, errno);
	fill_tmpfile(data, buff);
	close(fd);
}

static int	handle_signal_and_cleanup(t_data *data, int fd, char *line)
{
	if (g_sig_received && close(fd) == 0)
	{
		data->panic = true;
		free(line);
		unlink(data->tmp_file);
		return (0);
	}
	return (1);
}

static int	get_stdin_input(t_data *data, int fd, char *limiter)
{
	char	*line;

	write(STDOUT_FILENO, "> ", 2);
	line = get_next_line(STDIN_FILENO);
	while (line && !g_sig_received)
	{
		line = here_doc_exp(data, line);
		if (ft_strncmp(limiter, line, ft_strlen(limiter)) == MATCH)
		{
			free(line);
			break ;
		}
		if (write(fd, line, ft_strlen(line)) == -1)
			panic_exit(data, errno);
		free(line);
		write(STDOUT_FILENO, "> ", 2);
		line = get_next_line(STDIN_FILENO);
	}
	return (handle_signal_and_cleanup(data, fd, line));
}

static void	prep_heredoc(t_data *data)
{
	signal(SIGQUIT, SIG_IGN);
	signal(SIGINT, handle_heredoc_sigint);
	data->stdin_cpy = dup(STDIN_FILENO);
	gen_rand_fname(data);
}

int	here_doc(char *limiter, t_data *data)
{
	int		fd;

	prep_heredoc(data);
	fd = open(data->tmp_file, O_WRONLY | O_CREAT, 0666);
	if (fd == -1)
		panic_exit(data, errno);
	if (get_stdin_input(data, fd, limiter))
	{
		close(fd);
		fd = open(data->tmp_file, O_RDONLY);
		if (fd == -1)
			panic_exit(data, errno);
		close(data->stdin_cpy);
	}
	if (g_sig_received)
	{
		if (dup2(data->stdin_cpy, STDIN_FILENO) == -1)
			panic_exit(data, errno);
		close(data->stdin_cpy);
	}
	unlink(data->tmp_file);
	signal(SIGINT, handle_par_sigint);
	return (fd);
}
