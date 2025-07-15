#ifndef LEXER_H
# define LEXER_H

#include <stdio.h>
#include <stdlib.h>
#include <readline/readline.h>
#include <readline/history.h>
#include "lexer.h"

typedef enum e_token_type
{
    WORD,
    PIPE,           
    REDIR_IN,       
    REDIR_OUT,
    REDIR_APPEND,
    HEREDOC
}   t_token_type;

typedef struct s_token
{
    t_token_type    type;
    char            *value;
    struct s_token  *next;
}   t_token;

int ft_strcmp(const char *s1, const char *s2);
char **split_words(const char *line, int *count);
t_token_type get_token_type(const char *str);
const char      *token_type_to_str(t_token_type type);
t_token	*create_token_list(char **tokens, int count);


#endif
