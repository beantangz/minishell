/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_cmd.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mleineku <mleineku@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/15 12:13:27 by mleineku          #+#    #+#             */
/*   Updated: 2025/08/16 19:40:34 by mleineku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cmd.h"
#include "garbage.h"
#include "libft.h"
#include "unistd.h"

t_command	**allocate_commands(t_token *token, t_garbage **p)
{
	int	cmd_count;

	cmd_count = count_commands(token) + 1;
	return (gc_malloc(sizeof(t_command *) * (cmd_count + 1), p));
}

int	fill_commands_from_tokens(t_token *tok, t_command **cmds, t_garbage **p)
{
	t_token	*start;
	int		i;

	i = 0;
	start = tok;
	while (tok)
	{
		if (tok->type == TK_PIPE)
		{
			cmds[i] = init_cmd_seg(start, tok, 1, p);
			parse_infiles(start, tok, cmds[i], p);
			start = tok->next;
			i++;
		}
		tok = tok->next;
	}
	cmds[i] = init_cmd_seg(start, NULL, 0, p);
	parse_infiles(start, NULL, cmds[i], p);
	cmds[i + 1] = NULL;
	return (0);
}

t_command	**token_to_command(t_token *token, t_garbage **p)
{
	t_command	**commands;

	commands = allocate_commands(token, p);
	if (!commands)
		return (NULL);
	fill_commands_from_tokens(token, commands, p);
	return (commands);
}
