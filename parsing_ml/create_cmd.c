/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_cmd.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mleineku <mleineku@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/15 12:13:27 by mleineku          #+#    #+#             */
/*   Updated: 2025/07/20 17:55:48 by mleineku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cmd.h"
#include "garbage.h"
#include "libft.h"
#include "unistd.h"

char	**token_list_to_argv(t_token *start, t_token *end, t_garbage *poubelle)
{
	int		count = 0;
	t_token	*tmp;
	t_token	*prev;
	char	**argv;
	int		i = 0;

	tmp = start;
	prev = NULL;
	while (tmp && tmp != end)
	{
		if (tmp->type == WORD && (!prev || !(prev->type == REDIR_IN ||
			prev->type == REDIR_OUT || prev->type == REDIR_APPEND ||
			prev->type == HEREDOC)))
			count++;
		prev = tmp;
		tmp = tmp->next;
	}
	argv = gc_malloc(sizeof(char *) * (count + 1), &poubelle);
	if (!argv)
		return (NULL);
	tmp = start;
	prev = NULL;
	while (tmp && tmp != end)
	{
		if (tmp->type == WORD && (!prev || !(prev->type == REDIR_IN 
			|| prev->type == REDIR_OUT || prev->type == REDIR_APPEND 
			|| prev->type == HEREDOC)))
			argv[i++] = ft_strdup(tmp->value, poubelle);
		prev = tmp;
		tmp = tmp->next;
	}
	argv[i] = NULL;
	return (argv);
}

t_command	*init_cmd_seg(t_token *s, t_token *f, int is_pipe, t_garbage *p)
{
	t_command	*cmd;

	cmd = gc_malloc(sizeof(t_command), &p);
	if (!cmd)
		return (NULL);
	cmd -> argv = token_list_to_argv(s, f, p);
	cmd -> has_pipe = is_pipe;
	cmd -> fd_in = STDIN_FILENO;
	cmd -> fd_out = STDOUT_FILENO;
	cmd -> heredocs = NULL;
	cmd -> infile = NULL;
	cmd -> outfile = NULL;
	cmd -> append_out = 0;
	cmd -> use_heredoc = 0;
	if (cmd -> has_pipe)
	{
		pipe(cmd->pipe_fd);
		cmd->fd_out = cmd ->pipe_fd[1];
	}
	return (cmd);
}

int	count_commands(t_token *token)
{
	int count = 1;
	while (token)
	{
		if (token->type == TK_PIPE)
			count++;
		token = token->next;
	}
	return (count);
}

void	setup_pipe_fds(t_command **cmds, int i)
{
	if (i > 0)
		cmds[i]->fd_in = cmds[i - 1]->pipe_fd[0];
}


// Ajoute un heredoc à la liste
t_heredoc	*heredoc_add(t_heredoc **list, char *delimiter, t_garbage *p)
{
	t_heredoc *new;
	
	new = gc_malloc(sizeof(t_heredoc), &p);
	new->delimiter = ft_strdup(delimiter, p);
	new->next = NULL;
	if (!*list)
		*list = new;
	else
	{
		t_heredoc *tmp = *list;
		while (tmp->next)
			tmp = tmp->next;
		tmp->next = new;
	}
	return new;
}

void	parse_infiles(t_token *s, t_token *e, t_command *cmd, t_garbage *p)
{
	t_token *tmp;
	t_heredoc *last_heredoc = NULL;

	tmp = s;
	while (tmp && tmp != e)
	{
		if ((tmp->type == REDIR_IN || tmp->type == REDIR_OUT || tmp->type == REDIR_APPEND ||
			 tmp->type == HEREDOC) && tmp->next && tmp->next->type == WORD)
		{
			if (tmp->type == REDIR_IN)
			{
				cmd->infile = ft_strdup(tmp->next->value, p);
				cmd->use_heredoc = 0;
			}
			else if (tmp->type == REDIR_OUT || tmp->type == REDIR_APPEND)
			{
				cmd->outfile = ft_strdup(tmp->next->value, p);
				cmd->append_out = (tmp->type == REDIR_APPEND);
			}
			else if (tmp->type == HEREDOC)
			{
				last_heredoc = heredoc_add(&cmd->heredocs, tmp->next->value, p);
				cmd->use_heredoc = 1;
			}
			tmp = tmp->next;
		}
		tmp = tmp->next;
	}
	if (cmd->use_heredoc && last_heredoc)
		cmd->infile = ft_strdup(last_heredoc->delimiter, p);
}



t_command **token_to_command(t_token *token, t_garbage *poubelle)
{
	int			cmd_count;
	t_command	**commands;
	t_token		*start;
	t_token		*current;
	int			i;

	i = 0;
	cmd_count = count_commands(token) + 1;
	commands = gc_malloc(sizeof(t_command *) * cmd_count, &poubelle);
	if (!commands)
		return (NULL);
	start = token;
	current = token;
	while (current)
	{
		if (current->type == TK_PIPE)
		{
			commands[i] = init_cmd_seg(start, current, 1, poubelle);
			parse_infiles(start, current, commands[i], poubelle);
			if (i > 0)
				setup_pipe_fds(commands, i);
			start = current->next;
			i++;
		}
		current = current -> next;
	}
	commands[i] = init_cmd_seg(start, NULL, 0, poubelle);
	parse_infiles(start, NULL, commands[i], poubelle);
	if (i > 0)
		setup_pipe_fds(commands, i);
	commands[i + 1] = NULL;
	return (commands);
}

void	print_cmd(t_command *cmd)
{
	int i = 0;
	while (cmd -> argv[i])
		{
			printf("argv[%d] = %s\n", i, cmd -> argv[i]);
			i++;
		}
	printf("fd_in = %d\n", cmd->fd_in);
	printf("fd_out = %d\n", cmd->fd_out);
	printf("has_pipe = %d\n", cmd -> has_pipe);
	printf("infile : %s\n", cmd->infile);
	printf("outfile : %s\n", cmd->outfile);
	printf("has use_heredoc : %d\n", cmd->use_heredoc);
	printf("append ? : %d\n", cmd -> append_out);
	printf("\n");
}
