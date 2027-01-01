/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idioumas <idioumas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/23 21:27:10 by asoumare          #+#    #+#             */
/*   Updated: 2025/02/25 20:55:23 by idioumas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	quit(t_stock *slack)
{
	if (slack)
	{
		free(slack);
		slack = NULL;
	}
}

void	free_env(t_list *env)
{
	t_list	*current;

	while (env->content)
	{
		if (env->next)
		{
			current = env;
			env = env->next;
			free(current->content);
			free(current);
		}
		else
			break ;
	}
	free(env->content);
	free(env);
}

int	close_shell(t_stock *slack, t_csi **lst)
{
	int	i;

	i = slack->e_code;
	free_env(slack->env);
	ft_free_tab(slack->s_env);
	ft_free_tab(slack->cmd_x);
	ft_free_cmd(slack->cmd);
	ft_lstclear(&(slack->lst_redir), free);
	ft_free_tab(slack->path);
	free(slack->child_pid);
	free_cmds_intels_list(lst);
	free(slack);
	exit(i);
}
