/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   build_tree.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: espinto- <espinto-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/08 14:40:00 by espinto-          #+#    #+#             */
/*   Updated: 2025/01/09 01:57:19 by espinto-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BUILD_TREE_H
# define BUILD_TREE_H

# include "minishell.h"
# include "structs.h"

# define READF_MODE 0
# define HDOC_MODE 1
# define TRCR_MODE 2
# define APPEN_MODE 3
# define START_PIPELINE 0

/*					in constr.c / constr_b.c								*/
//t_tree	*extract_redir(char **tokens, t_tree *node, t_data *data);
t_tree	*construct_tree(char **tokens, t_tree *node, t_data *data);

/*					in constr_helper.c								*/
int		is_redir(char *token);
void	find_cmd_pos_size(char **tokens, t_cmd *cmd);
char	**rearrange_tokens(t_data *data, char ***tokens);

/*					in nodes_1.c / nodes_2.c								*/
t_tree	*and_constr(t_data *data);
t_tree	*exec_constr(t_data *data, char **cmds);
t_tree	*heredoc_constr(t_data *data, char **tokens);
t_tree	*or_constr(t_data *data);
t_tree	*pipe_constr(t_data *data, int pipeline);
t_tree	*redir_constr(t_data *data, char **tokens);
t_tree	*subshell_constr(t_data *data);

#endif
