/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redir_manager.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idioumas <idioumas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/26 18:51:41 by idioumas          #+#    #+#             */
/*   Updated: 2025/02/26 18:57:57 by idioumas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	creat_heredoc(int *fd_in, char *str, char *tmpfile)
{
	close(*fd_in);
	*fd_in = open(tmpfile, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR);
	if (*fd_in == -1)
		print_context("Error open file for heredoc\n", 2);
	write(*fd_in, str, ft_strlen(str));
	close(*fd_in);
}

void	handle_redir_creation(int *fd_in, int *fd_out, t_stock *intel)
{
	if (intel->redir == 1)
		redir_creation(fd_in, fd_out, intel->lst_redir, intel);
}

int	handle_heredoc_out(int *fd_in, t_csi *lst, char *tmp_file)
{
	if (lst->heredoc)
		creat_heredoc(fd_in, lst->hcontent, tmp_file);
	if (lst->heredoc == 1)
	{
		*fd_in = open(tmp_file, O_RDWR);
		if (*fd_in == -1)
		{
			print_context("Error opening file\n", 2);
			return (0);
		}
		unlink(tmp_file);
	}
	return (1);
}

int	handle_dup2_out(int fd_in, int fd_out)
{
	if (dup2(fd_in, STDIN_FILENO) == -1)
	{
		print_context("Error dup2 in to write outfile\n", 2);
		return (0);
	}
	if (dup2(fd_out, STDOUT_FILENO) == -1)
	{
		print_context("Error dup2 out to write file\n", 2);
		return (0);
	}
	return (1);
}

int	fct_stdout(int fd_out, t_csi *lst, t_stock *intel)
{
	if (intel->fd_in == fd_out)
		fd_out = dup(fd_out);
	handle_redir_creation(&(intel->fd_in), &fd_out, intel);
	if (intel->fd_in == fd_out)
		fd_out = dup(fd_out);
	if (intel->redir == 0)
	{
		if (fd_out != 1)
			close(fd_out);
		fd_out = 1;
	}
	if (!handle_heredoc_out(&(intel->fd_in), lst, "tmpfile"))
		return (0);
	if (!handle_dup2_out(intel->fd_in, fd_out))
		return (0);
	if (fd_out != 1)
		close(fd_out);
	return (1);
}
