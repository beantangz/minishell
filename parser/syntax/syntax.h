/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hsebiane <hsebiane@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/16 18:36:55 by hsebiane          #+#    #+#             */
/*   Updated: 2025/07/17 13:25:16 by hsebiane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SYNTAX_H
# define SYNTAX_H

# include "../core/parser.h"
# include "../lexer/lexer.h"
# include "syntax.h"
# include <stdio.h>

int		skip_quoted(const char *str, int i);
int		syntax_redir(char *str, char c);
int		syntax_redir_pos(char *str, char c, int *pos);
void	error_msg(char *str, int pos, char c);
int		check_all_syntax_errors(char *input);
int		check_redirection_syntax(char *str, char redir, int *pos);
int		check_pipe_syntax(char *str, int *pos);
int		check_unclosed_quotes(const char *line);

#endif