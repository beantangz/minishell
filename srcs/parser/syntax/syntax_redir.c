/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_redir.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hsebiane <hsebiane@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/16 18:39:17 by hsebiane          #+#    #+#             */
/*   Updated: 2025/07/18 13:41:07 by hsebiane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"
#include "syntax.h"

// Vérifie qu'il y a une cible après une redirection
int	check_redir_target(char *str, int i, int *pos)
{
    while (str[i] == ' ')
        i++;
    if (!str[i] || str[i] == '|' || str[i] == '<' || str[i] == '>')
    {
        *pos = i;
        return (1);
    }
    return (0);
}

// Vérifie les erreurs de redirection comme "<<<" ou ">>>"
int	check_redirection_syntax(char *str, char redir, int *pos)
{
    int	i;
    int	count;

    i = 0;
    while (str[i])
    {
        i = skip_quoted(str, i);
        if (!str[i])
            break ;
        count = 0;
        while (str[i] == redir || str[i] == ' ')
        {
            if (str[i] == redir)
                count++;
            i++;
        }
        if (count >= 3)
        {
            *pos = i;
            return (1);
        }
        if (count == 1 || count == 2)
        {
            if (check_redir_target(str, i, pos))
                return (2);
        }
        if (str[i])
            i++;
    }
    return (0);
}

