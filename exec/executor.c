/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mleineku <mleineku@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/15 12:13:27 by mleineku          #+#    #+#             */
/*   Updated: 2025/07/15 23:09:41 by mleineku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "exec.h"

char	**token_list_to_argv(t_token *tokens, t_garbage *poubelle)
{
	int		count = 0;
	t_token	*tmp = tokens;
	char	**argv;
	int		i = 0;

	while (tmp)
	{
		if (tmp->type == WORD)
			count++;
		tmp = tmp->next;
	}
	argv = gc_malloc(sizeof(char *) * (count + 1), &poubelle);
	if (!argv)
		return (NULL);
	tmp = tokens;
	while (tmp)
	{
		if (tmp->type == WORD)
			argv[i++] = strdup(tmp->value, &poubelle);
		tmp = tmp->next;
	}
	argv[i] = NULL;
	return (argv);
}

t_command	*token_to_cmd(t_token *token, t_garbage *poubelle)
{
	t_command *cmd;

	cmd = gc_malloc(sizeof(t_command), &poubelle);
	cmd -> argv = token_list_to_argv(token);
	cmd -> fd_in = 0;
	cmd -> fd_out = 1;
	cmd -> pipe_fd[1] = -1;
	cmd -> pipe_fd[2] = -1;
	
}

