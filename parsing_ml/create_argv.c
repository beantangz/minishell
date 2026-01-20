/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_argv.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mleineku <mleineku@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/15 16:53:23 by mleineku          #+#    #+#             */
/*   Updated: 2025/08/15 20:13:35 by mleineku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cmd.h"
#include "garbage.h"
#include "libft.h"
#include "unistd.h"

int	is_real_arg(t_token *token, t_token *prev)
{
	if (token->type != WORD)
		return (0);
	if (prev && (prev->type == REDIR_IN || prev->type == REDIR_OUT
			|| prev->type == REDIR_APPEND || prev->type == HEREDOC))
		return (0);
	return (1);
}

int	count_args(t_token *start, t_token *end)
{
	t_token	*tmp;
	t_token	*prev;
	int		count;

	count = 0;
	prev = NULL;
	tmp = start;
	while (tmp && tmp != end)
	{
		if (is_real_arg(tmp, prev))
			count++;
		prev = tmp;
		tmp = tmp->next;
	}
	return (count);
}

void	fill_argv(char **argv, t_token *start, t_token *end,
	t_garbage **poubelle)
{
	t_token	*tmp;
	t_token	*prev;
	int		i;

	i = 0;
	prev = NULL;
	tmp = start;
	while (tmp && tmp != end)
	{
		if (is_real_arg(tmp, prev))
			argv[i++] = ft_strdup(tmp->value, poubelle);
		prev = tmp;
		tmp = tmp->next;
	}
	argv[i] = NULL;
}

char	**token_list_to_argv(t_token *start, t_token *end, t_garbage **poubelle)
{
	int		count;
	char	**argv;

	count = count_args(start, end);
	argv = gc_malloc(sizeof(char *) * (count + 1), poubelle);
	if (!argv)
		return (NULL);
	fill_argv(argv, start, end, poubelle);
	return (argv);
}
