/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_infile.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mleineku <mleineku@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/15 16:55:46 by mleineku          #+#    #+#             */
/*   Updated: 2025/08/15 18:16:08 by mleineku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cmd.h"
#include "garbage.h"
#include "libft.h"
#include "unistd.h"

int	is_redirection_with_word(t_token *tok)
{
	if (!tok || !tok->next)
		return (0);
	if (tok->next->type != WORD)
		return (0);
	return (tok->type == REDIR_IN || tok->type == REDIR_OUT
		|| tok->type == REDIR_APPEND || tok->type == HEREDOC);
}

void	handle_heredoc(t_command *cmd, t_token *tok,
	t_garbage **p, t_heredoc **last_heredoc)
{
	*last_heredoc = heredoc_add(&cmd->heredocs, tok->next->value, p);
	cmd->infile = ft_strdup(tok->next->value, p);
	cmd->use_heredoc = 1;
}

void	handle_infile(t_command *cmd, t_token *tok, t_garbage **p)
{
	cmd->infile = ft_strdup(tok->next->value, p);
	cmd->use_heredoc = 0;
}

void	handle_outfile(t_command *cmd, t_token *tok, t_garbage **p)
{
	cmd->outfile = ft_strdup(tok->next->value, p);
	cmd->append_out = (tok->type == REDIR_APPEND);
}

void	parse_infiles(t_token *s, t_token *e, t_command *cmd, t_garbage **p)
{
	t_token		*tmp;
	t_heredoc	*last_heredoc;

	last_heredoc = NULL;
	tmp = s;
	while (tmp && tmp != e)
	{
		if (is_redirection_with_word(tmp))
		{
			if (tmp->type == HEREDOC)
				handle_heredoc(cmd, tmp, p, &last_heredoc);
			else if (tmp->type == REDIR_IN)
				handle_infile(cmd, tmp, p);
			else
				handle_outfile(cmd, tmp, p);
			tmp = tmp->next;
		}
		tmp = tmp->next;
	}
}
