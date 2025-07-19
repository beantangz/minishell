/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   history.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hsebiane <hsebiane@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/18 13:45:54 by hsebiane          #+#    #+#             */
/*   Updated: 2025/07/19 18:02:57 by hsebiane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <readline/readline.h>
#include <readline/history.h>
#include <stdlib.h>
#include <stdio.h>
#include "builtins.h"

#define HISTORY_FILE ".minishell_history"

void	save_history(void)
{
	if (write_history(HISTORY_FILE) != 0)
		fprintf(stderr, "Erreur lors de la sauvegarde de l'historique.\n");
}

void	handle_input_history(char *line)
{
	if (line && *line)
		add_history(line);
}

