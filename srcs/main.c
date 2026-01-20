/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mleineku <mleineku@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/15 12:33:26 by hsebiane          #+#    #+#             */
/*   Updated: 2025/08/16 20:38:21 by mleineku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "exec.h"
#include "minishell_utils.h"

void	minishell_loop(char ***env, t_garbage **env_gc)
{
	char		*input;
	char		**tokens;
	int			count;
	t_command	**commands;
	t_garbage	*poubelle;

	setup_interactive_signals();
	while (1)
	{
		poubelle = NULL;
		input = get_user_input();
		if (is_line_empty(input) || check_all_syntax_errors(input))
		{
			free(input);
			cleanup(poubelle);
			continue ;
		}
		commands = parse_input(input, &count, &poubelle, &tokens);
		exec_pipeline(commands, env, &poubelle, env_gc);
		free_tokens_array(tokens, count);
		free(input);
		cleanup(poubelle);
	}
}

char	**init_env(char **env, t_garbage **p)
{
	int		i;
	char	**new_env;

	i = 0;
	while (env[i])
		i++;
	new_env = gc_malloc(sizeof(char *) * (i + 1), p);
	if (!new_env)
		return (NULL);
	i = 0;
	while (env[i])
	{
		new_env[i] = ft_strdup(env[i], p);
		i++;
	}
	new_env[i] = NULL;
	return (new_env);
}

int	main(int ac, char **av, char **env)
{
	char		**my_env;
	t_garbage	*env_gc;

	env_gc = NULL;
	(void)ac;
	(void)av;
	print_banner();
	my_env = init_env(env, &env_gc);
	minishell_loop(&my_env, &env_gc);
	cleanup(env_gc);
	return (0);
}
