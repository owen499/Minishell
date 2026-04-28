/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   head.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: owen <owen@infograb.net>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/28 21:50:00 by owen              #+#    #+#             */
/*   Updated: 2026/04/28 21:50:00 by owen             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <fcntl.h>
#include "../../includes/minishell.h"

#define HEAD_BUF 4096
#define HEAD_DEFAULT_N 10

static int	parse_n_flag(char **args, int *start)
{
	int	n;

	n = HEAD_DEFAULT_N;
	if (args[*start] && ft_strequ(args[*start], "-n") && args[*start + 1])
	{
		n = ft_atoi(args[*start + 1]);
		*start += 2;
	}
	return (n);
}

static int	print_lines(int fd, int n)
{
	char	*buf;
	ssize_t	r;
	int		lines;
	int		i;

	buf = malloc(HEAD_BUF + 1);
	r = read(fd, buf, HEAD_BUF);
	buf[r] = '\0';
	lines = 0;
	i = 0;
	while (buf[i] && lines < n)
	{
		if (buf[i] == '\n')
			lines++;
		write(1, &buf[i], 1);
		i++;
	}
	free(buf);
	return (0);
}

static void	print_err(char *msg)
{
	int	(*pf)(const char *, ...);

	pf = printf;
	pf(msg);
	pf(": no such file\n");
	g_status = 1;
}

static int	open_target(char *name)
{
	char	path[64];
	int		fd;

	ft_memcpy(path, name, ft_strlen(name) + 1);
	fd = open(path, O_RDONLY);
	if (fd < 0)
		print_err(name);
	return (fd);
}

int			run_head(char **args)
{
	int	start;
	int	n;
	int	fd;

	start = 1;
	n = parse_n_flag(args, &start);
	if (!args[start])
	{
		print_lines(0, n);
		return (1);
	}
	fd = open_target(args[start]);
	if (fd < 0)
		return (1);
	print_lines(fd, n);
	close(fd);
	return (1);
}
