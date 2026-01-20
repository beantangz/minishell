/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hsebiane <hsebiane@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/15 19:26:31 by hsebiane          #+#    #+#             */
/*   Updated: 2025/08/15 15:08:05 by hsebiane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LEXER_H
# define LEXER_H

# include "libft.h"
# include "syntax.h"
# include <ctype.h>
# include <readline/history.h>
# include <readline/readline.h>
# include <stdbool.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>

typedef enum e_token_type
{
	WORD,
	TK_PIPE,
	REDIR_IN,
	REDIR_OUT,
	REDIR_APPEND,
	HEREDOC
}					t_token_type;

typedef struct s_token
{
	t_token_type	type;
	char			*value;
	struct s_token	*next;
}					t_token;

int					ft_strcmp(const char *s1, const char *s2);
char				**split_words(const char *line, int *count);
t_token_type		get_token_type(const char *str);
const char			*token_type_to_str(t_token_type type);
t_token				*create_token_list(char **tokens, int count);
int					check_syntax_errors(char *input);
void				print_tokens(t_token *token_list);
void				free_token_list(t_token *token_list);
void				free_tokens_array(char **tokens, int count);
void				merge_echo_args(t_token *t);
void				free_words(char **words, int count);
int					is_space(char c);
char				*extract_quoted(const char **line);
char				*extract_word(const char **line);

#endif
