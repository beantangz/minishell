# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: mleineku <mleineku@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/07/15 14:20:12 by hsebiane          #+#    #+#              #
#    Updated: 2025/08/16 20:46:29 by mleineku         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# Compiler & options
CC      := cc
CFLAGS  := -Wall -Wextra -Werror -Iincludes
LIBS    := -lreadline

# Projet
NAME    := minishell

# Répertoires
SRC_DIR     := srcs
LEXER_DIR   := $(SRC_DIR)/parser/lexer
SYNTAX_DIR  := $(SRC_DIR)/parser/syntax
BUILTINS_DIR := $(SRC_DIR)/builtins
SIGNALS_DIR := $(SRC_DIR)/signals
BANNER_DIR := $(SRC_DIR)/banner
LIBFT_DIR := libft_gc_malloc
LIBFT := $(LIBFT_DIR)/libft.a

# Fichiers sources
SRC := \
    $(SRC_DIR)/main.c \
    $(SRC_DIR)/minishell_utils.c \
    $(LEXER_DIR)/lexer.c \
    $(LEXER_DIR)/lexer2.c \
    $(LEXER_DIR)/lexer_utils.c \
    $(LEXER_DIR)/lexer_utils2.c \
    $(LEXER_DIR)/tokenizer.c \
    $(SYNTAX_DIR)/syntax_error.c \
    $(SYNTAX_DIR)/syntax_utils.c \
    $(SYNTAX_DIR)/syntax_redir.c \
    $(SYNTAX_DIR)/syntax_pipe.c \
    $(SYNTAX_DIR)/syntax_quote.c \
    $(BUILTINS_DIR)/history.c \
    $(SIGNALS_DIR)/signals_interactive.c \
    $(SIGNALS_DIR)/signals_heredoc.c \
    $(BANNER_DIR)/banner.c \
    garbage/garbage.c \
    parsing_ml/create_cmd.c \
    parsing_ml/create_argv.c \
    parsing_ml/create_utils.c \
    parsing_ml/parse_infile.c \
    exec/exec.c \
    exec/exec_utils.c \
    exec/exec_utils2.c \
    exec/exec_heredocs.c \
    exec/exec3.c \
    exec/echo.c \
    exit_status/exit_status.c \
    srcs/expansion/expand_exit_status.c \
    exec/builtins_child.c \
    exec/builtins_parent.c \
    exec/export_utils.c \
    exec/export.c \
    exec/unset.c \
    exec/env.c

# Fichiers objets
OBJ := $(SRC:.c=.o)

# Règles de base
all: $(NAME)

$(NAME): $(LIBFT) $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^ $(LIBS) $(LIBFT)

$(LIBFT):
	make -C $(LIBFT_DIR)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ)
	make -C $(LIBFT_DIR) clean
	make -C $(LIBFT_DIR) clean

fclean: clean
	rm -f $(NAME)
	make -C $(LIBFT_DIR) fclean

re: fclean all