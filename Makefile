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

fclean: clean
	rm -f $(NAME)

re: fclean all