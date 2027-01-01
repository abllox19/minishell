/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idioumas <idioumas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/25 20:42:58 by asoumare          #+#    #+#             */
/*   Updated: 2025/02/26 18:46:20 by idioumas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	clean_and_close(t_stock *intel, t_csi *tlst, int *fd)
{
	if (intel->pid2 != 0 || intel->pid_in_between != 0)
	{
		free_cmds_intels_list(&tlst);
		close(fd[1]);
		end_of_process(fd, intel->path, intel, intel->child_pid);
		close(fd[0]);
	}
}

void	run_and_save(t_stock *intel, t_csi *lst, int *fd)
{
	if (intel->pid_in_between == 0)
		child_in_between(fd, intel, intel->fd_in, lst);
	else
	{
		close(fd[1]);
		if (intel->fd_in != 0)
			close(intel->fd_in);
		intel->fd_in = fd[0];
	}
}

void	pipex(t_stock *intel, t_csi *tlst)
{
	int				fd[2];
	int				flag;
	t_csi			*lst;

	init_pipex(intel, tlst, &flag);
	lst = tlst;
	intel->head_intel_lst = tlst;
	set_signal_parent_exec();
	next_handler(lst, fd, &flag);
	while (lst->next)
	{
		if (flag == 0)
		{
			if (pipe(fd) == -1)
				exit(1);
		}
		flag = 0;
		redir_and_built_in(intel, &lst, fd, &(intel->pid_in_between));
		run_and_save(intel, lst, fd);
		clean_and_next(intel, &lst);
	}
	redir_and_built_in(intel, &lst, fd, &(intel->pid2));
	out_child(intel, fd, lst);
	clean_and_close(intel, tlst, fd);
}
