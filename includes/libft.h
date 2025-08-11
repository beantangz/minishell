/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   libft.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hsebiane <hsebiane@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/28 15:37:02 by mleineku          #+#    #+#             */
/*   Updated: 2025/08/09 11:37:46 by hsebiane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LIBFT_H
# define LIBFT_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42

# endif

# ifndef OPEN_MAX
#  define OPEN_MAX 1024

# endif

# include "garbage.h"
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <unistd.h>

int		ft_atoi(const char *nptr);
void	ft_bzero(void *s, size_t n);
void	*ft_calloc(size_t nmemb, size_t size, t_garbage *poubelle);
int		ft_isalpha(int c);
int		ft_isdigit(int c);
int		ft_isalnum(int c);
int		ft_isascii(int c);
int		ft_isprint(int c);
void	*ft_memchr(const void *s, int c, size_t n);
int		ft_memcmp(const void *s1, const void *s2, size_t n);
void	*ft_memcpy(void *dest, const void *src, size_t n);
void	*ft_memmove(void *dest, const void *src, size_t n);
void	*ft_memset(void *s, int c, size_t n);
char	*ft_strchr(const char *s, int c);
size_t	ft_strlen(const char *str);
char	*ft_strdup(const char *s, t_garbage *poubelle);
char	*ft_strjoin(char *s1, char *s2, t_garbage *poubelle);
size_t	ft_strlcat(char *dst, const char *src, size_t siz);
size_t	ft_strlcpy(char *dst, const char *src, size_t siz);
int		ft_strncmp(const char *s1, const char *s2, size_t n);
int		ft_strncmp(const char *s1, const char *s2, size_t n);
char	*ft_strnstr(const char *big, const char *little, size_t len);
char	*ft_strrchr(const char *s, int c);
char	*ft_substr(char const *s, unsigned int start, size_t len, t_garbage *p);
int		ft_tolower(int c);
int		ft_toupper(int c);
char	*ft_strtrim(char const *s1, char const *set, t_garbage *poubelle);
char	**ft_split(char const *s, char c, t_garbage *poubelle);
char	*ft_itoa(int n, t_garbage *poubelle);
char	*ft_strmapi(char const *s, char (*f)(unsigned int, char));
void	ft_striteri(char *s, void (*f)(unsigned int, char *));
void	ft_putchar_fd(char c, int fd);
void	ft_putstr_fd(char *c, int fd);
void	ft_putendl_fd(char *c, int fd);
void	ft_putnbr_fd(int n, int fd);
int		ft_printf(const char *format, ...);
void	print_number_hexa(unsigned int l, int *count);
void	print_upper_hexa(unsigned int l, int *count);
void	print_memmory_hexa(unsigned long long addr, int *count);
void	printf_memmory(void *ptr, int *count);
void	unsigned_print(unsigned int i, int *count);
void	ft_putnbr(int n, int *count);
void	ft_putstr(char *c, int *count);
char	*get_next_line(int fd, t_garbage *poubelle);
char	*clean(char **stash, t_garbage *poubelle);
void	ft_switchup(char **stash, char **buffer, t_garbage *poubelle);
int		linefinished(char *str);
int		tchek(int fd, char **stash);
char	*readfile(int fd, char **stash, t_garbage *poubelle);

#endif