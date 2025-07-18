/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_pipe.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hsebiane <hsebiane@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/17 11:56:41 by hsebiane          #+#    #+#             */
/*   Updated: 2025/07/18 13:41:24 by hsebiane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"
#include "syntax.h"

int	check_pipe_syntax(char *str, int *pos)
{
	int	i;
	int	last_was_pipe;

	i = 0;
	last_was_pipe = 1; // Pour détecter un pipe en début de ligne
	while (str[i])
	{
		int tmp = i;             // <-- Sauvegarde de la position actuelle
		i = skip_quoted(str, i); // <-- On saute la chaîne entre quotes si il y en a

		if (i != tmp) {          // <-- Si on a sauté une quote, on considère qu'on a un mot valide
			last_was_pipe = 0;   // donc plus un pipe juste avant
			continue;            // on passe à la suite (nouvelle itération)
		}

		if (!str[i])
			break;

		if (str[i] == '|')
		{
			if (last_was_pipe)
			{
				if (pos)
					*pos = i;
				return (1); // Pipe en début, fin ou double
			}
			last_was_pipe = 1;
		}
		else if (str[i] != ' ' && str[i] != '\t')
			last_was_pipe = 0;

		i++;
	}
	if (last_was_pipe)
	{
		if (pos)
			*pos = i - 1;
		return (1); // Pipe en fin de ligne
	}
	return (0);
}

