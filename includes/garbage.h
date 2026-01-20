/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   garbage.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mleineku <mleineku@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/15 18:43:44 by mleineku          #+#    #+#             */
/*   Updated: 2025/08/15 20:26:16 by mleineku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GARBAGE_H
# define GARBAGE_H

# include <stdlib.h>

typedef struct s_garbage
{
	void				*adr;
	struct s_garbage	*next;
}						t_garbage;

void					*gc_malloc(size_t size, t_garbage **caca);
void					cleanup(t_garbage *poubelle);
void					cleanup_and_exit(t_garbage **poubelle, int status);

#endif
