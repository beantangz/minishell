/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mleineku <mleineku@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/21 15:29:05 by mleineku          #+#    #+#             */
/*   Updated: 2025/08/16 20:59:19 by mleineku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXEC_H
# define EXEC_H

# include "cmd.h"
# include "libft.h"
# include <fcntl.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <unistd.h>

void	setup_heredoc(t_command *cmd);
void	close_unused_pipes(t_command **cmds, int i);
void	close_fds(t_command *cmd);
void	handle_redirections(t_command *cmd);
int		is_directory(const char *path);
int		is_executable_file(const char *path);
void	exec_child(t_command **cmds, int i, char **env, t_garbage **p);
void	launch_command(t_command **cmds, char **env, int i, t_garbage **p);
void	exec_pipeline(t_command **c, char ***e, t_garbage **p, t_garbage **g);
char	*get_env(char *name, char **env);
char	*get_path(char *cmd, char **env, t_garbage **p);
void	do_cd(t_command *cmds, char **env, t_garbage **p);
int		is_builtin_parent(char *cmd);
void	exec_parent(t_command *cmd, char ***env, t_garbage **p);
int		is_builtin(char *str);
void	do_echo(t_command *cmds);
void	do_pwd(void);
void	exec_builtin(t_command *cmds);
int		is_valid_identifier(const char *str);
void	print_export(char **env);
int		var_exists(char **env, const char *var, size_t len);
void	add_new_var(char ***envp, const char *var, t_garbage **p);
void	set_env_var(char ***envp, const char *var, t_garbage **p);
void	do_export(t_command *cmd, char ***envp, t_garbage **p);
void	do_unset(t_command *cmd, char ***envp, t_garbage **p);
void	do_env(char **env);
void	do_exit(t_garbage **poubelle);
void	do_echo(t_command *cmds);

#endif