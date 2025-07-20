/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hsebiane <hsebiane@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 19:37:05 by hsebiane          #+#    #+#             */
/*   Updated: 2025/07/20 19:37:27 by hsebiane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <stdio.h>

void ft_cd(char **args)
{
    if (!args[1])
    {
        // Pas d'argument, on ne fait rien ou on peut afficher une erreur
        fprintf(stderr, "cd: missing argument\n");
        return;
    }

    // args[1] est le chemin à changer
    if (chdir(args[1]) == -1)
    {
        perror("cd");
    }
}
