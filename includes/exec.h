/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: espinto- <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/22 16:25:15 by espinto-          #+#    #+#             */
/*   Updated: 2025/01/10 13:11:08 by espinto-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXEC_H
# define EXEC_H

# include "structs.h"

# define SLASH 1
# define RD 0
# define WR 1
# define CHARSET "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789"
# define CHARSET_LEN 36
# define TMP_EXT ".tmp"
# define TMP_NAME_LEN 11
# define TMP_EXT_LEN 4 

/*					in check_cmds.c											*/
char	*check_cmds_access(char *cmd, t_data *data);

/*					in get_path.c											*/
char	**get_path(t_data *data);

/*					in here_doc.c											*/
int		here_doc(char *limiter, t_data *data);

/*					in redirection_helper.c									*/
void	redir_in(t_tree *node, t_data *data);
void	redir_out_creat(t_tree *node, t_data *data);
void	redir_out_append(t_tree *node, t_data *data);

/*					in run_tree_1.c / pipes.c								*/
int		check_builtins_fork(char **args, t_data *data);
int		check_builtins_nofork(t_tree *node, char **args, t_data *data);
int		simple_wait(pid_t pid, t_data *data);
void	wait_processes(t_data *data);
void	run_tree(t_tree *node, t_data *param);

/*					in pipes.c												*/
void	run_pipe(t_tree *node, t_data *data);
void	close_all_fds(t_data *data);
void	solve_pipes_child(t_data *data);
void	solve_pipes_inpipe(t_data *data);

#endif
