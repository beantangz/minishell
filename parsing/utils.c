/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hsebiane <hsebiane@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/15 12:18:14 by hsebiane          #+#    #+#             */
/*   Updated: 2025/07/15 14:07:14 by hsebiane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"

int	ft_strcmp(const char *s1, const char *s2)
{
	while (*s1 && *s2 && (*s1 == *s2))
	{
		s1++;
		s2++;
	}
	return ((unsigned char)*s1 - (unsigned char)*s2);
}

t_token_type	get_token_type(const char *str)
{
	if (ft_strcmp(str, "|") == 0)
		return (PIPE);
	if (ft_strcmp(str, "<") == 0)
		return (REDIR_IN);
	if (ft_strcmp(str, ">") == 0)
		return (REDIR_OUT);
	if (ft_strcmp(str, "<<") == 0)
		return (HEREDOC);
	if (ft_strcmp(str, ">>") == 0)
		return (REDIR_APPEND);
	return (WORD);
}

const char	*token_type_to_str(t_token_type type)
{
	switch (type)
	{
	case WORD:
		return ("WORD");
	case PIPE:
		return ("PIPE");
	case REDIR_IN:
		return ("REDIR_IN");
	case REDIR_OUT:
		return ("REDIR_OUT");
	case REDIR_APPEND:
		return ("REDIR_APPEND");
	case HEREDOC:
		return ("HEREDOC");
	default:
		return ("UNKNOWN");
	}
}
t_token	*create_token_list(char **tokens, int count)
{
	t_token			*head;
	t_token			*curr;
	t_token			*new_token;
	t_token_type	type;

	head = NULL;
	curr = NULL;
	for (int i = 0; i < count; i++)
	{
		new_token = malloc(sizeof(t_token));
		if (!new_token)
			return (NULL);
		new_token->value = strdup(tokens[i]);
		new_token->type = get_token_type(tokens[i]);
		new_token->next = NULL;
		if (!head)
			head = new_token;
		else
			curr->next = new_token;
		curr = new_token;
	}
	return (head);
}

char	**split_words(const char *line, int *count)
{
	char		**words;
	int			i;
	int			len;
	const char	*start;

	words = malloc(sizeof(char *) * 100);
	i = 0;
	while (*line)
	{
		while (isspace(*line))
			line++;
		if (*line == '\0')
			break ;
		if (*line == '|' || *line == '<' || *line == '>')
		{
			if ((*line == '<' || *line == '>') && *(line + 1) == *line)
		
			{
				words[i++] = strndup(line, 2);
				line += 2;
			}
			else
			{
				words[i++] = strndup(line, 1);
				line++;
			}
		}
		else
		{
			start = line;
			while (*line && !isspace(*line) && *line != '|' && *line != '<'
				&& *line != '>')
				line++;
			len = line - start;
			words[i++] = strndup(start, len);
		}
	}
	words[i] = NULL;
	*count = i;
	return (words);
}
