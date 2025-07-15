/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mleineku <mleineku@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/15 12:13:27 by mleineku          #+#    #+#             */
/*   Updated: 2025/07/15 12:25:53 by mleineku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "exec.h"

char	**token_list_to_argv(t_token *tokens)
{
	int		count = 0;
	t_token	*tmp = tokens;
	char	**argv;
	int		i = 0;

	while (tmp)
	{
		if (tmp->type == T_WORD)
			count++;
		tmp = tmp->next;
	}
	argv = malloc(sizeof(char *) * (count + 1));
	if (!argv)
		return (NULL);
	tmp = tokens;
	while (tmp)
	{
		if (tmp->type == T_WORD)
			argv[i++] = strdup(tmp->value);
		tmp = tmp->next;
	}
	argv[i] = NULL;
	return (argv);
}

void	execute_simple_command(t_token *tokens, char **envp)
{
	char	**argv;
	pid_t	pid;
	int	status;

	argv = token_list_to_argv(tokens);
	pid = fork();
	if (pid < 0)
		perror("fork");
	else if (pid == 0)
	{
		if (execvp(argv[0], argv) == -1)
		{
			perror("execvp");
			exit(EXIT_FAILURE);
		}
	}
	else
		waitpid(pid, &status, 0);
	for (int i = 0; argv[i]; i++)
		free(argv[i]);
	free(argv);
}

