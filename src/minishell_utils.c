/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idioumas <idioumas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/01 22:36:27 by idioumas          #+#    #+#             */
/*   Updated: 2025/02/26 18:56:58 by idioumas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	cancel_heredoc(int c)
{
	(void)c;
	close(STDIN_FILENO);
}

void	free_intel(t_stock *intel)
{
	free_cmds_intels_list(&(intel->head_intel_lst));
	ft_free_cmd(intel->cmd);
	ft_free_tab(intel->s_env);
	ft_free_tab(intel->cmd_x);
	ft_free_tab(intel->path);
	free(intel->child_pid);
	ft_lstclear(&(intel->env), free);
	ft_lstclear(&(intel->lst_redir), free);
	free(intel);
}

int	check_fork(int *fd)
{
	pid_t	pid;

	pid = fork();
	if (pid == -1)
	{
		close(fd[0]);
		close(fd[1]);
		exit (0);
	}
	else if (pid == 0)
		set_signal_child();
	return (pid);
}

int	next_child(int *fd, t_stock *intel, t_csi *lst)
{
	int		check;
	char	**cms;

	cms = NULL;
	close(fd[1]);
	check = fct_stdout(fd[0], lst, intel);
	close(fd[0]);
	if (check != 0)
		exec_cmd(&(intel->cmd_x), intel);
	if (check != 1)
	{
		ft_free_tab(cms);
		ft_free_tab(intel->path);
	}
	exit (1);
}
