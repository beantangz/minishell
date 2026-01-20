/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals_heredoc.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hsebiane <hsebiane@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/13 17:54:45 by mleineku          #+#    #+#             */
/*   Updated: 2025/08/15 14:47:47 by hsebiane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "signals.h"
#include <readline/readline.h>
#include <signal.h>
#include <unistd.h>

static int	*heredoc_flag(void)
{
	static int	flag = 0;

	return (&flag);
}

void	handle_sigint_heredoc(int signum)
{
	(void)signum;
	*heredoc_flag() = 1;
	rl_replace_line("", 0);
	rl_done = 1;
	write(1, "\n", 1);
}

void	setup_heredoc_signals(void)
{
	*heredoc_flag() = 0;
	signal(SIGINT, handle_sigint_heredoc);
	signal(SIGQUIT, SIG_IGN);
}

int	heredoc_interrupted(void)
{
	return (*heredoc_flag());
}
