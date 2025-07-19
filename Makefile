<<<<<<< HEAD
# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: hsebiane <hsebiane@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/07/15 14:20:12 by hsebiane          #+#    #+#              #
#    Updated: 2025/07/18 14:11:36 by hsebiane         ###   ########.fr        #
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
    $(BUILTINS_DIR)/history.c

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
=======
NAME        = minishell

# Compilateur et flags
CC          = cc
CFLAGS      = -Wall -Wextra -Werror

# Librairies externes si readline
LIBS        = -lreadline

# Répertoires
SRC_DIR     = .
PARSING_DIR = parsing
EXEC_DIR    = exec

# Fichiers sources
SRCS        = $(SRC_DIR)/main.c \
              $(PARSING_DIR)/utils.c \
              $(EXEC_DIR)/executor.c

# Objets
OBJS        = $(SRCS:.c=.o)

# En-têtes
INCLUDES    = -I$(PARSING_DIR) -I$(EXEC_DIR)

# Règles
all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(INCLUDES) $(LIBS) -o $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -f $(OBJS)
>>>>>>> mleineku

fclean: clean
	rm -f $(NAME)

<<<<<<< HEAD
re: fclean all

.PHONY: all clean fclean re
=======
re: fclean all
>>>>>>> mleineku
