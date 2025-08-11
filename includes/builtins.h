/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hsebiane <hsebiane@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/18 13:46:46 by hsebiane          #+#    #+#             */
/*   Updated: 2025/08/11 13:06:13 by hsebiane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BUILTINS_H
# define BUILTINS_H

# include <stdbool.h>

void	save_history(void);
void	handle_input_history(char *line);

bool	is_n_option(const char *str);
void	ft_echo(char **args, int fd);

void	ft_pwd(char **args);

void	ft_cd(char **args);

#endif
