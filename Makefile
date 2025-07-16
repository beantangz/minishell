# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: hsebiane <hsebiane@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/07/15 14:20:12 by hsebiane          #+#    #+#              #
#    Updated: 2025/07/16 13:18:37 by hsebiane         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# Compiler & options
CC      := cc
CFLAGS  := -Wall -Wextra -Werror
LIBS    := -lreadline

# Projet
NAME    := minishell_lexer

# Répertoires
SRC_DIR := .
LEXER_DIR := lexer
PARSER_DIR := parser

# Fichiers sources
SRC := \
	$(SRC_DIR)/main.c \
	$(LEXER_DIR)/lexer.c \
	$(LEXER_DIR)/lexer_utils.c \
	$(PARSER_DIR)/parser.c \
	$(PARSER_DIR)/parsing_utils.c \
	$(PARSER_DIR)/syntax.c

# Objets
OBJ := $(SRC:.c=.o)

# Headers (ajoute en fonction de ton projet réel)
HEADERS := $(LEXER_DIR)/lexer.h $(PARSER_DIR)/parser.h

# Règles de base
all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^ $(LIBS)

%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
