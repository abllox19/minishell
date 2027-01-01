/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipe_handler.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idioumas <idioumas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/26 15:19:32 by idioumas          #+#    #+#             */
/*   Updated: 2025/02/26 16:14:09 by idioumas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

int	handle_heredoc2(int *fd_in, t_csi *lst)
{
	creat_heredoc(fd_in, lst->hcontent, "tmpfile");
	*fd_in = open("tmpfile", O_RDWR);
	if (*fd_in == -1)
		return (0);
	unlink("tmpfile");
	return (1);
}

int	handle_dup2(int fd_in, int *fd)
{
	if (dup2(fd_in, STDIN_FILENO) == -1)
	{
		print_context("Error dup2 in to write outfilex\n", 2);
		close(fd[0]);
		return (0);
	}
	if (fd_in > 0)
		close(fd_in);
	if (dup2(fd[1], STDOUT_FILENO) == -1)
	{
		print_context("Error dup2 out to write file\n", 2);
		close(fd[1]);
		return (0);
	}
	return (1);
}

int	in_between(int *fd, int fd_in, t_csi *lst, t_stock *intel)
{
	close(fd[0]);
	redir_creation(&fd_in, &fd[1], intel->lst_redir, intel);
	if (lst->heredoc)
	{
		if (!handle_heredoc2(&fd_in, lst))
			return (0);
	}
	if (fd[0] == -1)
		return (0);
	if (!handle_dup2(fd_in, fd))
		return (0);
	close(fd[0]);
	return (1);
}

int	child_in_between(int *fd, t_stock *intel, int fd_in, t_csi *lst)
{
	int	check;

	check = 1;
	check = in_between(fd, fd_in, lst, intel);
	close(fd[0]);
	close(fd[1]);
	if (check != 0)
		exec_cmd(&(intel->cmd_x), intel);
	if (check != 1)
	{
		ft_free_tab(intel->path);
	}
	exit(1);
}
