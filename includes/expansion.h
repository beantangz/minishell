/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hsebiane <hsebiane@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/22 23:41:45 by hsebiane          #+#    #+#             */
/*   Updated: 2025/07/23 00:05:46 by hsebiane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "garbage.h"
#include "cmd.h"
#include "exec.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef EXPANSION_H
# define EXPANSION_H

char	*expand_exit_status(char *str, t_garbage *poubelle);
void	expand_all_exit_status(t_command **commands, t_garbage **poubelle);

#endif
