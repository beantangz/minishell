/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hsebiane <hsebiane@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/16 11:12:00 by hsebiane          #+#    #+#             */
/*   Updated: 2025/07/16 12:39:59 by hsebiane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

// Avance l'indice i pour passer complètement guillemets simples ou doubles,
// en tenant compte des caractères échappés.
int skip_quoted(const char *str, int i)
{
    char quote;

    while (str[i] && (str[i] == '\'' || str[i] == '"'))
    {
        quote = str[i];
        i++; // On passe le quote ouvrant
        while (str[i] && str[i] != quote)
        {
            if (str[i] == '\\')
                i++; // Ignorer le caractère échappé '\'
            i++;
        }
        if (!str[i]) // Fin de chaîne sans quote fermante
            break;
        i++; // On passe la quote fermante
    }
    return i;
}

int	syntax_redir(char *str, char c)
{
	int	i;
	int	j;

	i = 0;
	while (str[i])
	{
		i = skip_quoted(str, i);
		if (!str[i])
			break;

		j = 0;
		while (str[i] == c || str[i] == ' ')
		{
			if (str[i] == c)
				j++;
			i++;
		}
		if (j >= 3)
		{
            error_msg(str, i, c);
            return 1;
        }
		if (str[i])
			i++;
	}
	return (0);
}

int syntax_redir_pos(char *str, char c, int *pos)
{
    int i = 0;
    int j;

    while (str[i])
    {
        i = skip_quoted(str, i);
        if (!str[i])
            break;

        j = 0;
        while (str[i] == c || str[i] == ' ')
        {
            if (str[i] == c)
                j++;
            i++;
        }
        if (j >= 3)
        {
            *pos = i;
            return 1;
        }
        if (str[i])
            i++;
    }
    return 0;
}

void error_msg(char *str, int pos, char c)
{
    (void)str;
    printf("Erreur de syntaxe du token '%c' a la position %d\n", c, pos);
}
