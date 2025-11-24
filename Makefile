# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: nleoni <nleoni@student.42.fr>              +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/10/24 15:51:25 by espinto-          #+#    #+#              #
#    Updated: 2025/01/14 17:46:09 by espinto-         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

################################################################################
#							COLOURS											   #
################################################################################
RED		= \033[1;31m
GREEN	= \033[1;32m
YELLOW	= \033[1;33m
BLUE	= \033[1;34m
CYAN	= \033[1;36m
RESET	= \033[0m

ERASE = \033[0K\r

define progress_bar
	@printf "$(ERASE)$(GREEN)[$(1)/$(2)] $(CYAN)Compiling: $(3)...$(RESET)\r"
	@sleep 0.02
endef

CURRENT_INDEX := 0

################################################################################
#							COMPILATION										   #
################################################################################
CC						= cc
CFLAGS					= -Wall -Werror -Wextra -g
RL_LIB					= readline
NAME					= minishell

################################################################################
#							DIRECTORIES										   #
################################################################################
INCLUDES				= includes
LIBFT					= ft
LIBFT_DIR				= libft
SRCS_DIR				= srcs
OBJS_DIR				= objs

################################################################################
#							FILES											   #
################################################################################
BUILTINS_DIR			= builtins
BUILTINS_FILES			= cd \
						  cd_utils \
						  echo \
						  echo_utils \
						  env \
						  export \
						  exit \
						  pwd \
						  unset
BUILTINS_SRCS			= $(addprefix $(BUILTINS_DIR)/, $(BUILTINS_FILES))

BUILTINS_UTILS_DIR		= builtins_utils
BUILTINS_UTILS_FILES	= char_gestion \
						  export_parsing \
						  export_utils_parsing \
						  load_parsing \
						  pre_parsing \
						  split_parsing \
						  split_utils \
						  utils_parsing
BUILTINS_UTILS_SRCS		= $(addprefix $(BUILTINS_UTILS_DIR)/, $(BUILTINS_UTILS_FILES))

CONSTRUCTOR_DIR			= constructor
CONSTRUCTOR_FILES		= constr \
						  constr_helper \
						  nodes_1 \
						  nodes_2
CONSTRUCTOR_SRCS		= $(addprefix $(CONSTRUCTOR_DIR)/, $(CONSTRUCTOR_FILES))

SIG_DIR					= sig
SIG_FILES				= signals
SIG_SRCS				= $(addprefix $(SIG_DIR)/, $(SIG_FILES))

EXEC_DIR				= exec
EXEC_FILES				= check_cmds_access \
						  exec_helper \
						  get_path \
						  here_doc \
						  run_tree_1 \
						  run_tree_1b \
						  pipes \
						  redirection_helper
EXEC_SRCS				= $(addprefix $(EXEC_DIR)/, $(EXEC_FILES))

PARSING_DIR				= parsing
PARSING_FILES 			= parse_tokens \
						  parse_tokens_helper \
						  token_error
PARSING_SRCS			= $(addprefix $(PARSING_DIR)/, $(PARSING_FILES))

UTILS_DIR				= utils
UTILS_FILES				= arr_gestion \
						  array_manipulation \
						  array_manipulation_2 \
						  create_tab \
						  env_utils \
						  error_gestion \
						  exp_exit_stat \
						  expand \
						  expand_gestion \
						  expand_gestion_utils \
						  expand_manage \
						  expand_quotes \
						  expand_utils \
						  general_utils \
						  here_doc_exp \
						  here_doc_utils \
						  last_check \
						  linked_list \
						  memory \
						  process_wildcard \
						  quotes_utils \
						  start_parsing \
						  start_parsing_utils \
						  start_utils \
						  wildcard \
						  wildcard_gestion \
						  wildcard_utils
UTILS_SRCS				= $(addprefix $(UTILS_DIR)/, $(UTILS_FILES))

FILES					= main \
						  $(BUILTINS_SRCS) \
						  $(BUILTINS_UTILS_SRCS) \
						  $(CONSTRUCTOR_SRCS) \
						  $(EXEC_SRCS) \
						  $(PARSING_SRCS) \
						  $(SIG_SRCS) \
						  $(UTILS_SRCS)

SRCS_FILES				= $(addprefix $(SRCS_DIR)/, $(addsuffix .c, $(FILES)))
OBJS_FILES				= $(addprefix $(OBJS_DIR)/, $(addsuffix .o, $(FILES)))

TOTAL_FILES := $(words $(FILES))

################################################################################
#							RULES											   #
################################################################################
all: $(NAME)
	@printf "${GREEN}All done!\n${RESET}"

$(NAME): $(OBJS_FILES)
	@printf "\n${GREEN}minishell srcs compiled!\n${RESET}"
	@$(MAKE) -C $(LIBFT_DIR)
	@$(CC) $(OBJS_FILES) -o $(NAME) -L $(LIBFT_DIR) -l $(LIBFT) -l $(RL_LIB)

$(OBJS_DIR)/%.o: $(SRCS_DIR)/%.c
	$(eval CURRENT_INDEX := $(shell expr $(CURRENT_INDEX) + 1))
	@$(call progress_bar,$(CURRENT_INDEX),$(TOTAL_FILES), $<)
	@mkdir -p $(@D)
	@$(CC) $(CFLAGS) -I $(INCLUDES)/ -c $< -o $@

clean:
	@printf "${YELLOW}Cleaning minishell obj...\n${RESET}"
	@make clean -C $(LIBFT_DIR)
	@rm -rf $(OBJS_DIR)

fclean: clean
	@make -C $(LIBFT_DIR) fclean
	@rm -f $(NAME)
	@printf "${YELLOW}All clean!\n${RESET}"

re: fclean all

.PHONY: all re clean fclean
