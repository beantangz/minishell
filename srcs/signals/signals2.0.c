/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals2.0.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mleineku <mleineku@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 23:40:08 by mleineku          #+#    #+#             */
/*   Updated: 2025/08/13 01:11:57 by mleineku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include <signal.h>
#include "exit_status.h"
#include <readline/readline.h>
#include <readline/history.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>

extern int g_exit_status;

/* ----- MODE INTERACTIF ----- */
void	handle_sigint_interactive(int signum)
{
	(void)signum;
	g_exit_status = 130;
	rl_replace_line("", 0);
	write(1, "\n", 1);
	rl_on_new_line();
	rl_redisplay();
}

void	handle_sigquit_interactive(int signum)
{
	(void)signum;
	/* Ignorer complètement */
}

/* ----- MODE EXECUTION ----- */
void	handle_sigint_exec(int signum)
{
	(void)signum;
	g_exit_status = 130;
	write(1, "\n", 1);
}

void	handle_sigquit_exec(int signum)
{
	(void)signum;
	g_exit_status = 131;
	write(1, "Quit (core dumped)\n", 19);
}

/* ----- MODE HEREDOC ----- */
void	handle_sigint_heredoc(int signum)
{
	(void)signum;
	g_exit_status = 130;
	write(1, "\n", 1);
	close(STDIN_FILENO); // Forcer la fin du heredoc
}

/* ----- SETUP ----- */
void	setup_interactive_signals(void)
{
	signal(SIGINT, handle_sigint_interactive);
	signal(SIGQUIT, handle_sigquit_interactive);
}

void	setup_exec_signals(void)
{
	signal(SIGINT, handle_sigint_exec);
	signal(SIGQUIT, handle_sigquit_exec);
}

void	setup_heredoc_signals(void)
{
	signal(SIGINT, handle_sigint_heredoc);
	signal(SIGQUIT, SIG_IGN);
}

/* --------CHELOU----------*/

void	save_interactive_handlers(struct sigaction *old_int,
									struct sigaction *old_quit)
{
	struct sigaction sa_ign;
	sa_ign.sa_handler = SIG_IGN;
	sigemptyset(&sa_ign.sa_mask);
	sa_ign.sa_flags = 0;

	sigaction(SIGINT, &sa_ign, old_int);
	sigaction(SIGQUIT, &sa_ign, old_quit);
}

void	restore_interactive_handlers(struct sigaction *old_int,
										  struct sigaction *old_quit)
{
	sigaction(SIGINT, old_int, NULL);
	sigaction(SIGQUIT, old_quit, NULL);
}

/* dans l'enfant heredoc : SIGINT -> default (pour terminer l'enfant),
   SIGQUIT ignored to match bash behaviour for heredoc */
void	setup_heredoc_child_signals(void)
{
	struct sigaction sa_def;
	struct sigaction sa_ign;

	sa_def.sa_handler = SIG_DFL;
	sigemptyset(&sa_def.sa_mask);
	sa_def.sa_flags = 0;

	sa_ign.sa_handler = SIG_IGN;
	sigemptyset(&sa_ign.sa_mask);
	sa_ign.sa_flags = 0;

	sigaction(SIGINT, &sa_def, NULL);   /* Ctrl-C kills child reading heredoc */
	sigaction(SIGQUIT, &sa_ign, NULL);  /* ignore Ctrl-\ during heredoc */
}
