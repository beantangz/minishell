/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hsebiane <hsebiane@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/15 12:18:14 by hsebiane          #+#    #+#             */
/*   Updated: 2025/07/21 19:13:24 by hsebiane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"
#include "syntax.h"
#include <string.h> // memcpy

static int	is_space(char c)
{
	return (c == ' ' || c == '\t' || c == '\n');
}

static char	*ft_strdup_range(const char *start, size_t len, t_garbage **poubelle)
{
	char	*tmp;

	tmp = gc_malloc(len + 1, poubelle);
	if (!tmp)
		return (NULL);
	ft_memcpy(tmp, start, len);
	tmp[len] = '\0';
	return (ft_strdup(tmp, *poubelle));
}

static char	*extract_quoted(const char **line, t_garbage **poubelle)
{
	char		quote;
	const char	*start;
	char		*result;

	quote = **line;
	(*line)++;
	start = *line;
	while (**line && **line != quote)
		(*line)++;
	if (**line != quote)
		return (NULL);
	result = ft_strdup_range(start, *line - start, poubelle);
	(*line)++;
	return (result);
}

static char	*extract_word(const char **line, t_garbage **poubelle)
{
	const char	*start;
	size_t		len;

	if (**line == '\'' || **line == '"')
		return (extract_quoted(line, poubelle));
	start = *line;
	len = 0;
	while (**line && !is_space(**line) && **line != '|' && **line != '<'
		&& **line != '>')
	{
		(*line)++;
		len++;
	}
	if (len == 0)
		return (NULL);
	return (ft_strdup_range(start, len, poubelle));
}

static char	**gc_realloc_array(char **old, int old_count, int new_count, t_garbage **poubelle)
{
	char	**new_arr;
	int		i;

	new_arr = gc_malloc(sizeof(char *) * new_count, poubelle);
	if (!new_arr)
		return (NULL);
	i = 0;
	while (i < old_count)
	{
		new_arr[i] = old[i];
		i++;
	}
	if (old)
		free(old);
	return (new_arr);
}

void	free_words(char **words, int count)
{
	int	i;

	i = 0;
	while (i < count)
		free(words[i++]);
	free(words);
}

static char	**add_word(char **words, int *count, char *word, t_garbage **poubelle)
{
	char	**new_words;

	if (!word)
		return (words);
	new_words = gc_realloc_array(words, *count, *count + 2, poubelle);
	if (!new_words)
	{
		free(word);
		return (NULL);
	}
	new_words[*count] = word;
	(*count)++;
	new_words[*count] = NULL;
	return (new_words);
}

char	**split_words(const char *line, int *count, t_garbage **poubelle)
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
		if (*line == '\0')
			break ;
		if (*line == '|' || *line == '<' || *line == '>')
		{
			if ((*line == '<' || *line == '>') && *(line + 1) == *line)
			{
				word = ft_strdup_range(line, 2, poubelle);
				line += 2;
			}
			else
			{
				word = ft_strdup_range(line, 1, poubelle);
				line++;
			}
			words = add_word(words, &i, word, poubelle);
			if (!words)
				return (NULL);
			continue ;
		}
		word = extract_word(&line, poubelle);
		if (!word)
		{
			free_words(words, i);
			return (NULL);
		}
		words = add_word(words, &i, word, poubelle);
		if (!words)
		{
			free_words(words, i);
			return (NULL);
		}
	}
	*count = i;
	return (words);
}
