/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hsebiane <hsebiane@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/15 12:18:14 by hsebiane          #+#    #+#             */
/*   Updated: 2025/08/15 14:43:53 by hsebiane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"
#include "libft.h"
#include "syntax.h"

int	ft_strcmp(const char *s1, const char *s2)
{
	while (*s1 && *s2 && (*s1 == *s2))
	{
		s1++;
		s2++;
	}
	return ((unsigned char)*s1 - (unsigned char)*s2);
}

int	is_space(char c)
{
	return (c == ' ' || c == '\t' || c == '\n');
}

char	*extract_quoted(const char **line)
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
	result = strndup(start, *line - start);
	(*line)++;
	return (result);
}

char	*extract_word(const char **line)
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
