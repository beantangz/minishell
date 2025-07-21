/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mleineku <mleineku@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/21 15:29:05 by mleineku          #+#    #+#             */
/*   Updated: 2025/07/21 22:56:22 by mleineku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXEC_H
# define EXEC_H

#include "cmd.h"
#include <fcntl.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include "libft.h"
#include <sys/types.h>
#include <sys/wait.h>

void	setup_heredoc(t_command *cmd);
void	close_unused_pipes(t_command **cmds, int i);
void	close_fds(t_command *cmd);
void	handle_redirections(t_command *cmd);
void	exec_child(t_command **cmds, int i, char **env, t_garbage *p);
void	launch_command(t_command **cmds, char **env, int i, t_garbage *p);
void	exec_pipeline(t_command **cmds, char **env, t_garbage *p);
char	*get_env(char *name, char **env);
char	*get_path(char *cmd, char **env, t_garbage *p);
#endif