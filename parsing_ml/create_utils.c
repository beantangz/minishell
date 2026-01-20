/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mleineku <mleineku@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/15 16:54:31 by mleineku          #+#    #+#             */
/*   Updated: 2025/08/15 18:22:41 by mleineku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cmd.h"
#include "garbage.h"
#include "libft.h"
#include "unistd.h"

t_command	*init_cmd_seg(t_token *s, t_token *f, int is_pipe, t_garbage **p)
{
	t_command	*cmd;

	cmd = gc_malloc(sizeof(t_command), p);
	cmd->argv = token_list_to_argv(s, f, p);
	cmd->has_pipe = is_pipe;
	cmd->fd_in = STDIN_FILENO;
	cmd->fd_out = STDOUT_FILENO;
	cmd->heredocs = NULL;
	cmd->infile = NULL;
	cmd->outfile = NULL;
	cmd->append_out = 0;
	cmd->use_heredoc = 0;
	cmd->pid = -1;
	cmd->pipe_fd[0] = -1;
	cmd->pipe_fd[1] = -1;
	return (cmd);
}

int	count_commands(t_token *token)
{
	int	count;

	count = 1;
	while (token)
	{
		if (token->type == TK_PIPE)
			count++;
		token = token->next;
	}
	return (count);
}

t_heredoc	*heredoc_add(t_heredoc **list, char *delimiter, t_garbage **p)
{
	t_heredoc	*new;
	t_heredoc	*tmp;

	new = gc_malloc(sizeof(t_heredoc), p);
	new->delimiter = ft_strdup(delimiter, p);
	new->next = NULL;
	if (!*list)
		*list = new;
	else
	{
		tmp = *list;
		while (tmp->next)
			tmp = tmp->next;
		tmp->next = new;
	}
	return (new);
}
