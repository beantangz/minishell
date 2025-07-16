/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hsebiane <hsebiane@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/16 11:30:30 by hsebiane          #+#    #+#             */
/*   Updated: 2025/07/16 12:30:47 by hsebiane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSER_H
# define PARSER_H

# include <unistd.h>
# include <stdio.h>

int		skip_quoted(const char *str, int i);
int		syntax_redir(char *str, char c);
int		syntax_redir_pos(char *str, char c, int *pos);
void	error_msg(char *str, int pos, char c);

#endif