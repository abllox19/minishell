/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_handler_next.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idioumas <idioumas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/26 15:42:51 by idioumas          #+#    #+#             */
/*   Updated: 2025/02/26 18:52:14 by idioumas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

int	init_pipex(t_stock *intel, t_csi *tlst, int *flag)
{
	*flag = 0;
	intel->index = 0;
	intel->fd_in = 0;
	intel->child_pid = malloc(intel->n_cmd * sizeof(pid_t));
	if (!intel->child_pid)
	{
		free_cmds_intels_list(&tlst);
		free_intel(intel);
		exit(1);
	}
	intel->path = get_path(lst_to_str(intel->env));
	intel->s_env = lst_to_str(intel->env);
	return (1);
}

void	next_handler(t_csi	*lst, int *fd, int*flag)
{
	if (lst->next == NULL)
	{
		*flag = 1;
		if (pipe(fd) == -1)
			exit(1);
	}
}

void	redir_and_built_in(t_stock *intel, t_csi **lst,
	int *fd, pid_t *pid)
{
	save_redir((*lst)->contents, intel);
	check_display_built_in(intel->cmd_x, intel, lst, fd);
	*pid = check_fork(fd);
	intel->child_pid[intel->index++] = *pid;
}

void	out_child(t_stock*intel, int *fd, t_csi *lst)
{
	if (intel->pid2 == 0)
	{
		next_child(fd, intel, lst);
		lst = lst->next;
	}
	else
		close(fd[1]);
}

void	clean_and_next(t_stock *intel, t_csi **lst)
{
	ft_free_tab(intel->cmd_x);
	ft_lstclear(&(intel->lst_redir), free);
	intel->lst_redir = NULL;
	intel->cmd_x = NULL;
	*lst = (*lst)->next;
}
