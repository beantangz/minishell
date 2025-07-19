# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: hsebiane <hsebiane@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/07/15 14:20:12 by hsebiane          #+#    #+#              #
#    Updated: 2025/07/19 16:33:17 by hsebiane         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# Compiler & options
CC      := cc
CFLAGS  := -Wall -Wextra -Werror -Iincludes
LIBS    := -lreadline

# Projet
NAME    := minishell_lexer

# Répertoires
SRC_DIR     := srcs
LEXER_DIR   := $(SRC_DIR)/parser/lexer
SYNTAX_DIR  := $(SRC_DIR)/parser/syntax
BUILTINS_DIR := $(SRC_DIR)/builtins
SIGNALS_DIRS := $(SRC_DIR)/signals
BANNER_DIRS := $(SRC_DIR)/banner

# Fichiers sources
SRC := \
    $(SRC_DIR)/main.c \
    $(LEXER_DIR)/lexer.c \
    $(LEXER_DIR)/lexer_utils.c \
    $(LEXER_DIR)/tokenizer.c \
    $(SYNTAX_DIR)/syntax_error.c \
    $(SYNTAX_DIR)/syntax_utils.c \
    $(SYNTAX_DIR)/syntax_redir.c \
    $(SYNTAX_DIR)/syntax_pipe.c \
    $(SYNTAX_DIR)/syntax_quote.c \
    $(BUILTINS_DIR)/history.c \
    $(SIGNALS_DIRS)/signals.c \
    $(BANNER_DIRS)/banner.c
    

# Fichiers objets
OBJ := $(SRC:.c=.o)

# Règles de base
all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^ $(LIBS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re