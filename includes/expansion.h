/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mleineku <mleineku@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/22 23:41:45 by hsebiane          #+#    #+#             */
/*   Updated: 2025/08/16 19:33:53 by mleineku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXPANSION_H
# define EXPANSION_H

# include "cmd.h"
# include "exec.h"
# include "garbage.h"
# include "libft.h"
# include <stdio.h>
# include <stdlib.h>
# include <string.h>

char	*expand_exit_status(char *str, t_garbage *poubelle);
void	expand_all_variables(t_command **commands, t_garbage **poubelle);
char	*expand_env_variables(char *str, t_garbage **poubelle);

#endif
