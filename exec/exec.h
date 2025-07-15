/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mleineku <mleineku@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/15 12:10:18 by mleineku          #+#    #+#             */
/*   Updated: 2025/07/15 17:42:17 by mleineku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXEC_H
# define EXEC_H

#include "lexer.h"

void	execute_simple_command(t_token *tokens, char **envp);
char	**token_list_to_argv(t_token *tokens);

#endif