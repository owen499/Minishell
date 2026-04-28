/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tee.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: owen <owen@infograb.net>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/28 18:10:00 by owen              #+#    #+#             */
/*   Updated: 2026/04/28 18:10:00 by owen             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <fcntl.h>
#include "../../includes/minishell.h"

#define TEE_MAX_FILES 256

static int	count_files(char **args, int start)
{
	int	n;

	n = 0;
	while (args[start + n])
		n++;
	if (n > TEE_MAX_FILES)
		n = TEE_MAX_FILES;
	return (n);
}

static int	open_tee_files(char **args, int start, int append, int *fds)
{
	int	i;
	int	flags;
	int	failed;

	failed = 0;
	flags = O_WRONLY | O_CREAT | (append ? O_APPEND : O_TRUNC);
	i = -1;
	while (args[start + ++i] && i < TEE_MAX_FILES)
	{
		fds[i] = open(args[start + i], flags, 0644);
		if (fds[i] < 0)
		{
			ft_putstr_fd("minishell: tee: ", 2);
			ft_putstr_fd(args[start + i], 2);
			ft_putstr_fd(": ", 2);
			ft_putendl_fd(strerror(errno), 2);
			failed = 1;
		}
	}
	return (failed);
}

static void	copy_to_outputs(int *fds, int n)
{
	char	buf[4096];
	ssize_t	r;
	int		i;

	r = read(0, buf, sizeof(buf));
	while (r > 0)
	{
		write(1, buf, r);
		i = -1;
		while (++i < n)
			if (fds[i] >= 0)
				write(fds[i], buf, r);
		r = read(0, buf, sizeof(buf));
	}
}

static void	close_tee_files(int *fds, int n)
{
	int	i;

	i = -1;
	while (++i < n)
		if (fds[i] >= 0)
			close(fds[i]);
}

int			run_tee(char **args)
{
	int	fds[TEE_MAX_FILES];
	int	append;
	int	start;
	int	n;

	append = 0;
	start = 1;
	if (args[1] && ft_strequ(args[1], "-a"))
	{
		append = 1;
		start = 2;
	}
	n = count_files(args, start);
	g_status = open_tee_files(args, start, append, fds);
	copy_to_outputs(fds, n);
	close_tee_files(fds, n);
	return (1);
}
