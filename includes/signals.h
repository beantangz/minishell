/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mleineku <mleineku@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/19 17:41:58 by hsebiane          #+#    #+#             */
/*   Updated: 2025/08/13 01:12:03 by mleineku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SIGNALS_H
# define SIGNALS_H

void	setup_interactive_signals(void);
void	setup_exec_signals(void);
void	setup_heredoc_signals(void);
void	save_interactive_handlers(struct sigaction *old_int,
									struct sigaction *old_quit);
void	restore_interactive_handlers(struct sigaction *old_int,
										  struct sigaction *old_quit);
void	setup_heredoc_child_signals(void);

#endif
