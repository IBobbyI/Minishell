# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/05/09 16:27:56 by ipafnuto          #+#    #+#              #
#    Updated: 2025/09/23 13:13:36 by boschwie         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

DEFAULT		:= \033[0m
BOLD		:= \033[1m

BLUE		:= \033[34m
CYAN		:= \033[36m
GREEN		:= \033[32m
MAGEN		:= \033[35m
RED			:= \033[31m
YELL		:= \033[1;33m
CLEAR		:= \033c

DONE		:= ✅


NAME		:= minishell

SRC_DIR		:= src
SRC			:= main/main.c							\
			   main/context.c						\
			   main/environment.c					\
			   main/environment_acces.c				\
			   main/signal_handling.c				\
			   main/termconfig.c					\
			   main/init.c							\
			\
			   input/input_loop.c					\
			   input/readinput.c					\
			   input/prompt.c						\
			   input/input_checks.c					\
			   input/input_parsing.c				\
			   input/execution_wrapper.c			\
			\
			   parsing/lexer_main.c					\
			   parsing/lexer_states.c				\
			   parsing/lexer_utils.c				\
			   parsing/lexer_handlers.c				\
			   parsing/expansions_main.c			\
			   parsing/expansions_split.c			\
			   parsing/expansions_vars.c			\
			   parsing/dequote.c					\
			   parsing/dequote_concat.c				\
			   parsing/path.c						\
			   parsing/resolve_paths.c				\
			\
			   command/command_io.c					\
			   command/command.c					\
			   command/heredoc_setup.c				\
			   command/heredoc_read.c				\
			   command/heredoc_write.c				\
			   command/heredoc_utils.c				\
			   command/process_redirections.c		\
			   command/parse_main.c					\
			   command/parse_utils.c				\
			\
			   execution/child_memory.c				\
			   execution/execution.c				\
			   execution/run_builtin.c				\
			   execution/exit_exec.c				\
			   execution/exec_single.c				\
			   execution/exec_error.c				\
			   execution/exec_utils.c				\
			   execution/wait.c						\
			\
			   builtins/cd.c						\
			   builtins/echo.c						\
			   builtins/env.c						\
			   builtins/export.c					\
			   builtins/export_extra.c				\
			   builtins/pwd.c						\
			   builtins/unset.c						\
			   builtins/exit.c						\
			   builtins/exit_extra.c				\
			\
			   helpers/char.c						\
			   helpers/std.c						\
			   helpers/file.c						\
			   helpers/print.c						\
			   helpers/string.c						\
			   helpers/string_array.c				\
			   helpers/string_extra.c				\
			   helpers/string_list.c				\
			   helpers/string_list_extra.c			\
			   helpers/write_exit_code.c			\
			   helpers/free.c						\
			   helpers/split.c						\
			   helpers/itoa.c						\
			   helpers/atoi.c						\
			   helpers/redir_list.c					\
			\
			   error/error_helpers.c				\
			   error/error_core.c					\
			   error/error_with_arg.c				\
			   error/error_domain.c					\
			   error/error_invalid.c				\
			   error/error_syntax.c					\
			\
# 			   main/debug.c

SRC			:= $(SRC:%=$(SRC_DIR)/%)

INC			:= inc

LIB			:= readline
#LIB_TARGET	:= .a

BUILD_DIR	:= build
OBJ			:= $(SRC:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)

CC			:= cc
CFLAGS		:= -Wall -Wextra -Werror -g3
CPPFLAGS	:= $(INC:%=-I%)

LDFLAGS		:= $(addprefix -L,$(dir $(LIB_TARGET)))
LDLIBS		:= $(addprefix -l,$(LIB))

MAKEFLAGS	+= --silent --no-print-directory


all		: $(NAME)

$(LIB_TARGET):
	printf "%-55b" "Compiling $(@F)... "
	$(MAKE) -C $(@D) > /dev/null
	touch $@
	echo "$(GREEN)$(DONE)$(DEFAULT)"

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	printf "%-55b" \
		"Compiling $(BOLD)$(patsubst $(SRC_DIR)/%,%,$<)... $(DEFAULT)"
	mkdir -p $(@D)
	$(CC) $(CFLAGS) $(CPPFLAGS) -o $@ -c $<
	echo "$(GREEN)$(DONE)$(DEFAULT)"

$(NAME): $(LIB_TARGET) $(OBJ)
	printf "%-55b" \
		"Compiling $(BOLD)$@... $(DEFAULT)"
	$(CC) $(LDFLAGS) $(OBJ) $(LDLIBS) -o $(NAME)
	echo "$(GREEN)$(DONE)$(DEFAULT)"

bonus	: all

clean	:
	printf "%-60b" "$(RED)Deleting $(BOLD)objects... $(DEFAULT)"
	rm -rf $(BUILD_DIR)
	echo "$(GREEN)$(DONE)$(DEFAULT)"

fclean	: clean
	printf "%-60b" "$(RED)Deleting $(BOLD)executables... $(DEFAULT)"
	rm -f $(NAME)
	echo "$(GREEN)$(DONE)$(DEFAULT)"

re		: fclean all

run		: all
	./$(NAME)

runv	: all
	valgrind \
		--leak-check=full --show-leak-kinds=all --track-fds=all	\
		--suppressions=valgrind.supp							\
		./$(NAME)

# Norm rule doesn't work properly when macro is not commented in debug.h
norm	:
	printf "%-55b" "Checking $(BOLD)Norminette $(DEFAULT)...";
	NORM_OUTPUT=$$(norminette -R CheckForbiddenSourceHeader $(SRC_DIR) $(INC) 2>&1); \
	ERRORS=$$(echo "$$NORM_OUTPUT" | grep -Ew "\w*.c: E|Error" || true); \
	if [ -n "$$ERRORS" ]; then \
		echo ""; \
		echo "$$ERRORS" | grep -Ew "\w*.c: E|Error" --color="always"; \
	else \
		echo "" ;\
		printf "%-55b" "👏$(BOLD)$(GREEN) Norm is okay$(DEFAULT)"; \
		echo "$(GREEN)$(DONE)$(DEFAULT)"; \
	fi

.PHONY: all bonus clean fclean re run runv norm
