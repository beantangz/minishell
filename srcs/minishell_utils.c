/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hsebiane <hsebiane@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/11 12:50:28 by hsebiane          #+#    #+#             */
/*   Updated: 2025/08/11 13:21:59 by hsebiane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell_utils.h"

int	handle_builtin(t_command **commands)
{
	int	output_fd;

	if (!commands || !commands[0] || !commands[0]->argv
		|| !commands[0]->argv[0])
		return (0);
	output_fd = 1;
	if (commands[0]->outfile)
	{
		output_fd = open(commands[0]->outfile, O_WRONLY | O_CREAT | O_TRUNC,
				0644);
		if (output_fd < 0)
			return (perror("open"), 1);
	}
	if (ft_strcmp(commands[0]->argv[0], "echo") == 0)
		return (ft_echo(commands[0]->argv, output_fd),
			(output_fd != 1 ? close(output_fd) : 0), 1);
	if (ft_strcmp(commands[0]->argv[0], "pwd") == 0)
		return (ft_pwd(commands[0]->argv),
			(output_fd != 1 ? close(output_fd) : 0), 1);
	if (ft_strcmp(commands[0]->argv[0], "cd") == 0)
		return (ft_cd(commands[0]->argv),
			(output_fd != 1 ? close(output_fd) : 0), 1);
	if (output_fd != 1)
		close(output_fd);
	return (0);
}

int	is_line_empty(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] != ' ' && str[i] != '\t' && str[i] != '\n')
			return (0);
		i++;
	}
	return (1);
}

char	*get_user_input(t_garbage **poubelle)
{
	char	*input;

	*poubelle = malloc(sizeof(t_garbage));
	input = readline("Minishell > ");
	if (!input)
	{
		write(1, "exit\n", 5);
		save_history();
		exit(0);
	}
	handle_input_history(input);
	return (input);
}

t_command	**parse_input(char *input, int *count, t_garbage **poubelle,
		char ***tokens)
{
	t_token *token_list;
	t_command **commands;

	*tokens = split_words(input, count);
	token_list = create_token_list(*tokens, *count);
	commands = token_to_command(token_list, *poubelle);
	expand_all_variables(commands, poubelle);
	free_token_list(token_list);
	return (commands);
}