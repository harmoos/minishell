/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   structs.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nleoni <nleoni@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/29 18:57:21 by espinto-          #+#    #+#             */
/*   Updated: 2025/01/11 18:31:10 by espinto-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef STRUCTS_H
# define STRUCTS_H

typedef enum e_enum
{
	SUBSHELL,
	REDIR,
	HERE_DOC,
	EXEC,
	PIPE,
	LOG_OR,
	LOG_AND
}	t_type;

typedef struct s_tree
{
	t_type			type;
	int				pipeline;
	int				hd_fd;
	char			**elements;
	struct s_tree	*left;
	struct s_tree	*right;
}	t_tree;

typedef struct s_token
{
	int				pos;
	int				prnthsis;
	t_type			type;
}	t_token;

typedef struct s_cmd
{
	int				start;
	int				size;
}		t_cmd;

typedef struct s_pars
{
	int				ntkns;
	t_token			tok;
	t_cmd			cmd;
	char			**block_l;
	char			**block_r;
	int				end_l;
	int				start_r;
	int				end_r;
}	t_pars;

typedef struct s_env
{
	char			*line;
	struct s_env	*next;
}	t_env;

typedef struct s_list
{
	char			**content_dbl;
	struct s_list	*next;
}	t_list;

typedef struct s_exp
{
	int				exp_true;
	int				*indexes;
	int				*stat_char;
	int				char_ex;
	int				exp_count;
	int				quit;
	int				no_split;
	int				len_exp;
	int				a_indx;
	int				j_wild;
	int				k_wild;
	int				j_pars;
	int				sz_pars;
	int				c_quotes;
	char			*status;
	char			*new_entry;
	char			*str_expand;
	char			*str_wild;
	char			**insert_b;
	char			**insert_in;
}	t_exp;

typedef struct s_data
{
	char			**env_tab;
	char			**shlvl;
	char			**args;
	char			**var;
	char			*line;
	int				nb_lines;
	t_exp			exp;
	t_env			*env_cp;
	int				nb_args;
	char			**paths;
	t_list			*mem_list;
	t_tree			*root;
	int				pipeline;
	pid_t			*pids;
	int				pipes[2][2];
	int				pipe_curr;
	int				pipe_next;
	int				stdin_cpy;
	int				pipe_index;
	int				cmd_nbr;
	bool			ex_flag;
	char			tmp_file[16];
	unsigned char	ex_stat;
	bool			panic;
}	t_data;

#endif
