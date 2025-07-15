/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   garbage.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mleineku <mleineku@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/15 18:43:44 by mleineku          #+#    #+#             */
/*   Updated: 2025/07/15 19:30:16 by mleineku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GARBAGE_H
# define GARBAGE_H

#include <stdlib.h>

typedef struct s_garbage
{
	void				*adr;
	struct s_garbage	*next;
}t_garbage;
+
#endif
