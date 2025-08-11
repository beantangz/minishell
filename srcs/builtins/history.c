/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   history.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hsebiane <hsebiane@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/18 13:45:54 by hsebiane          #+#    #+#             */
/*   Updated: 2025/08/09 11:38:52 by hsebiane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtins.h"
#include <readline/history.h>
#include <readline/readline.h>
#include <stdio.h>
#include <stdlib.h>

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
