/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hsebiane <hsebiane@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/15 19:26:31 by hsebiane          #+#    #+#             */
/*   Updated: 2025/07/21 19:15:02 by hsebiane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LEXER_H
# define LEXER_H

# include "libft.h"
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

char	**split_words(const char *line, int *count, t_garbage **poubelle);
t_token_type		get_token_type(const char *str);
const char			*token_type_to_str(t_token_type type);
t_token				*create_token_list(char **tokens, int count,
						t_garbage **poubelle);

int					check_syntax_errors(char *input);
void				print_tokens(t_token *token_list);
void				free_token_list(t_token *token_list);
void				free_tokens_array(char **tokens, int count);

#endif
