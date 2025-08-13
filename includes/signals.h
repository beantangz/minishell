/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mleineku <mleineku@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/19 17:41:58 by hsebiane          #+#    #+#             */
/*   Updated: 2025/08/13 17:59:56 by mleineku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SIGNALS_H
# define SIGNALS_H

# include "exec.h"

int		heredoc_interrupted(void);
void	setup_interactive_signals(void);
void	setup_heredoc_signals(void);

#endif