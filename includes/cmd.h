/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mleineku <mleineku@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/15 12:10:18 by mleineku          #+#    #+#             */
/*   Updated: 2025/08/16 19:52:36 by mleineku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CMD_H
# define CMD_H

# include "garbage.h"
# include "lexer.h"

typedef struct s_heredoc
{
	char				*delimiter;
	int					pipe_fd[2];
	struct s_heredoc	*next;
}						t_heredoc;

typedef struct s_command
{
	char				**argv;
	int					fd_in;
	int					fd_out;
	int					pipe_fd[2];
	int					has_pipe;
	pid_t				pid;
	t_heredoc			*heredocs;
	char				*infile;
	char				*outfile;
	int					append_out;
	int					use_heredoc;
}						t_command;

char					**token_list_to_argv(t_token *start, t_token *end,
							t_garbage **poubelle);
t_command				*init_cmd_seg(t_token *s, t_token *f, int is_pipe,
							t_garbage **p);
int						count_commands(t_token *tokens);
void					setup_pipe_fds(t_command **cmds, int i);
t_heredoc				*heredoc_add(t_heredoc **list, char *delimiter,
							t_garbage **p);
void					heredoc_info(t_token *s, t_token *e, t_command *cmd,
							t_garbage *p);
t_command				**token_to_command(t_token *t, t_garbage **poubelle);
void					print_cmd(t_command *cmd);
void					parse_infiles(t_token *s, t_token *e,
							t_command *cmd, t_garbage **p);
#endif