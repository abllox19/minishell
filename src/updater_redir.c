/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   updater_redir.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idioumas <idioumas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/26 18:37:56 by idioumas          #+#    #+#             */
/*   Updated: 2025/02/26 18:58:17 by idioumas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	new_stdin(t_stock *intel, int *fd_out, int *fd_in, t_list *cmds)
{
	int			is_directory;
	struct stat	path_stat;

	close(*fd_in);
	*fd_in = open(cmds->content + 1, O_RDONLY);
	is_directory = stat(cmds->content + 1, &path_stat);
	if (*fd_in == -1 || is_directory == 1)
	{
		close(*fd_out);
		perror(cmds->content + 1);
		free_intel(intel);
		exit (1);
	}
}

void	new_stdout(t_stock *intel, int *fd_out, int *fd_in, t_list *cmds)
{
	int			is_directory;
	struct stat	path_stat;

	intel->redir = 1;
	if (*fd_out > 0)
		close(*fd_out);
	*fd_out = open(cmds->content + 1, O_WRONLY | O_CREAT
			| O_TRUNC, S_IRUSR | S_IWUSR);
	is_directory = stat(cmds->content + 1, &path_stat);
	if (*fd_out == -1 || is_directory == 1)
	{
		perror(cmds->content + 1);
		close(*fd_in);
		free_intel(intel);
		exit (1);
	}
}

void	update_stdout(t_stock *intel, int *fd_out, int *fd_in, t_list *cmds)
{
	int			is_directory;
	struct stat	path_stat;

	intel->redir = 1;
	if (*fd_out > 0)
		close(*fd_out);
	*fd_out = open(cmds->content + 2, O_WRONLY | O_APPEND
			| O_CREAT, S_IRUSR | S_IWUSR);
	is_directory = stat(cmds->content + 2, &path_stat);
	if (*fd_out == -1 || is_directory == 1)
	{
		perror(cmds->content + 2);
		close(*fd_in);
		free_intel(intel);
		exit (1);
	}
}

void	redir_creation(int *fd_in, int *fd_out, t_list *cmds, t_stock *intel)
{
	intel->redir = 0;
	while (cmds)
	{
		if (ft_strncmp(cmds->content, ">>", 2) == 0)
			update_stdout(intel, fd_out, fd_in, cmds);
		else if (ft_strncmp(cmds->content, ">", 1) == 0)
			new_stdout(intel, fd_out, fd_in, cmds);
		else if (ft_strncmp(cmds->content, "<", 1) == 0)
			new_stdin(intel, fd_out, fd_in, cmds);
		cmds = cmds->next;
	}
}
