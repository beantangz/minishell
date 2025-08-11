/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell_utils.h                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hsebiane <hsebiane@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/11 12:50:40 by hsebiane          #+#    #+#             */
/*   Updated: 2025/08/11 12:58:56 by hsebiane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_UTILS_H
# define MINISHELL_UTILS_H

# include "banner.h"
# include "banner.h"
# include "builtins.h"
# include "cmd.h"
# include "expansion.h"
# include "lexer.h"
# include "minishell_utils.h"
# include "signals.h"
# include "syntax.h"
# include <readline/readline.h>
# include <stdlib.h>
# include <unistd.h>

int			is_line_empty(char *str);
char		*get_user_input(t_garbage **poubelle);
t_command	**parse_input(char *input, int *count, t_garbage **poubelle,
				char ***tokens);

int			handle_builtin(t_command **commands);

#endif
