/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mleineku <mleineku@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/15 12:10:18 by mleineku          #+#    #+#             */
/*   Updated: 2025/07/15 22:57:02 by mleineku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXEC_H
# define EXEC_H

#include "lexer.h"

typedef struct s_command
{
	char	**argv;
	int		fd_in;
	int		fd_out;
	int		pipe_fd[2];
	int		has_pipe;
	pid_t	pid;
}	t_command;

char	**token_list_to_argv(t_token *tokens, t_garbage *poubelle)

#endif