/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hsebiane <hsebiane@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/15 12:18:14 by hsebiane          #+#    #+#             */
/*   Updated: 2025/07/16 13:38:13 by hsebiane         ###   ########.fr       */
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

static int	is_space(char c)
{
	return (c == ' ' || c == '\t' || c == '\n');
}

static char	*extract_quoted(const char **line)
{
    char		quote;
    const char	*start;
    char		*result;

    quote = **line;
    (*line)++; // Skip opening quote
    start = *line;
    while (**line && **line != quote)
        (*line)++;
    if (**line != quote)
    {
        // Quote non fermante
        fprintf(stderr, "Erreur: quote non fermée\n");
        return (NULL);
    }
    result = strndup(start, *line - start);
    (*line)++; // Skip closing quote
    return (result);
}

static char	*extract_word(const char **line)
{
	const char	*start;
	size_t		len;

	if (**line == '\'' || **line == '"')
		return (extract_quoted(line));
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
	return (strndup(start, len));
}
void	free_words(char **words, int count)
{
	int	i;

	i = 0;
	while (i < count)
		free(words[i++]);
	free(words);
}

char	**split_words(const char *line, int *count)
{
	char **words = NULL;
	int i = 0;
	char *word;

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
				word = strndup(line, 2);
				line += 2;
			}
			else
			{
				word = strndup(line, 1);
				line++;
			}
			// Ajouter au tableau
			char **tmp = realloc(words, sizeof(char *) * (i + 2));
			if (!tmp)
			{
				free_words(words, i);
				return (NULL);
			}
			words = tmp;
			words[i++] = word;
			continue ;
		}
        word = extract_word(&line);
        if (!word)
        {
            free_words(words, i);
            return (NULL);
        }
        char **tmp = realloc(words, sizeof(char *) * (i + 2));
        if (!tmp)
        {
            free(word);
            free_words(words, i);
            return (NULL);
        }
        words = tmp;
        words[i++] = word;
	}
	if (words)
		words[i] = NULL;
	*count = i;
	return (words);
}