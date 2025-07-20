/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hsebiane <hsebiane@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/19 17:43:24 by hsebiane          #+#    #+#             */
/*   Updated: 2025/07/20 19:22:34 by hsebiane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdbool.h>
#include <unistd.h>
#include "libft.h"
#include "builtins.h"

bool is_n_option(const char *str)
{
    int i;

    if (str[0] != '-' || str[1] != 'n')
        return false;
    i = 2;
    while (str[i])
    {
        if (str[i] != 'n')
            return false;
        i++;
    }
    return true;
}

void ft_echo(char **args)
{
    int i = 1;
    bool newline = true;

    while (args[i] && is_n_option(args[i]))
    {
        newline = false;
        i++;
    }
    while (args[i])
    {
        ft_putstr_fd(args[i], 1);
        if (args[i + 1])
            ft_putchar_fd(' ', 1);
        i++;
    }
    if (newline)
        ft_putchar_fd('\n', 1);
}


/*
int	main(void)
{
	char	*cmd1[] = {"echo", "-n", "-n", "Hello", "world", NULL};
	char	*cmd2[] = {"echo", "Bonjour", NULL};

	echo(cmd1);
	echo(cmd2);
}
*/
