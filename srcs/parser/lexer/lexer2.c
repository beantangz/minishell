/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hsebiane <hsebiane@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/15 14:42:23 by hsebiane          #+#    #+#             */
/*   Updated: 2025/08/15 15:04:18 by hsebiane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"
#include "libft.h"
#include "syntax.h"

static void	merge_args(t_token *a, t_token *s, size_t len, char *j)
{
	t_token	*tmp;
	t_token	*f;

	j[0] = '\0';
	while (s && s->type == WORD)
	{
		ft_strlcat(j, s->value, len);
		if (s->next && s->next->type == WORD)
			ft_strlcat(j, " ", len);
		s = s->next;
	}
	tmp = a->next;
	while (tmp != s)
	{
		f = tmp;
		tmp = tmp->next;
		free(f->value);
		free(f);
	}
	free(a->value);
	a->value = j;
	a->next = s;
}

static void	process_echo(t_token *t)
{
	t_token	*a;
	t_token	*s;
	char	*j;
	size_t	len;

	a = t->next;
	if (a && a->type == WORD && !ft_strcmp(a->value, "-n"))
		a = a->next;
	len = 0;
	s = a;
	while (s && s->type == WORD)
	{
		len += ft_strlen(s->value) + 1;
		s = s->next;
	}
	if (!a || !len)
		return ;
	j = malloc(len);
	if (!j)
		return ;
	s = a;
	merge_args(a, s, len, j);
}

void	merge_echo_args(t_token *t)
{
	while (t)
	{
		if (t->type == WORD && !ft_strcmp(t->value, "echo"))
			process_echo(t);
		t = t->next;
	}
}
