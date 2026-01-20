/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_utils2.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hsebiane <hsebiane@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/15 14:42:42 by hsebiane          #+#    #+#             */
/*   Updated: 2025/08/15 15:04:09 by hsebiane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"
#include "libft.h"
#include "syntax.h"
#include <ctype.h>

static int	add_word(char ***words, int *i, char *word)
{
	char	**tmp;

	tmp = realloc(*words, sizeof(char *) * (*i + 2));
	if (!tmp)
	{
		free(word);
		free_words(*words, *i);
		return (0);
	}
	*words = tmp;
	(*words)[(*i)++] = word;
	return (1);
}

static char	*handle_operator(const char **line)
{
	char	*word;

	if (**line == '|' || **line == '<' || **line == '>')
	{
		if ((**line == '<' || **line == '>') && *(*line + 1) == **line)
		{
			word = strndup(*line, 2);
			*line += 2;
		}
		else
		{
			word = strndup(*line, 1);
			(*line)++;
		}
		return (word);
	}
	return (NULL);
}

char	**split_words(const char *line, int *count)
{
	char	**words;
	int		i;
	char	*word;

	words = NULL;
	i = 0;
	while (*line)
	{
		while (is_space(*line))
			line++;
		if (!*line)
			break ;
		word = handle_operator(&line);
		if (!word)
			word = extract_word(&line);
		if (!word || !add_word(&words, &i, word))
			return (NULL);
	}
	if (words)
		words[i] = NULL;
	*count = i;
	return (words);
}
