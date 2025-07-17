/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hsebiane <hsebiane@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/16 11:30:30 by hsebiane          #+#    #+#             */
/*   Updated: 2025/07/16 19:51:08 by hsebiane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSER_H
# define PARSER_H

# include "../lexer/lexer.h"
# include <stdio.h>
# include <unistd.h>

int		check_syntax_errors(char *input);
void	print_tokens(t_token *token_list);
void	free_token_list(t_token *token_list);
void	free_tokens_array(char **tokens, int count);

#endif