/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   garbage.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mleineku <mleineku@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/15 18:43:10 by mleineku          #+#    #+#             */
/*   Updated: 2025/07/15 23:26:34 by mleineku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "garbage.h"
#include <stdio.h>


void	*gc_malloc(size_t size, t_garbage **caca)
{
	void		*addr;
	t_garbage	*new;
	t_garbage	*current;

	addr = malloc(size);
	new = malloc(sizeof(t_garbage));
	current = *caca;
	new->adr = addr;
	if(!*caca)
	{
		*caca = new;
	}
	else
	{
		while(current->next != NULL)
		{
			current = current -> next;
		}
		current -> next = new;
	}
	new -> next = NULL;
	return(addr);
}

void	cleanup(t_garbage *poubelle)
{
	t_garbage *tmp;

	while (poubelle)
	{
		tmp = poubelle->next;
		free(poubelle->adr);
		free(poubelle);
		poubelle = tmp;
	}
}

