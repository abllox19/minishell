/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_intel_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idioumas <idioumas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/26 15:13:05 by idioumas          #+#    #+#             */
/*   Updated: 2025/02/26 16:05:27 by idioumas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	free_str_array(char **array)
{
	int	i;

	i = 0;
	if (array)
	{
		while (array[i])
		{
			free(array[i]);
			i++;
		}
		free(array);
	}
	array = NULL;
}

void	free_cmds_intels(t_csi *cmds)
{
	if (cmds)
	{
		free_str_array(cmds->cmd);
		free(cmds->hcontent);
		free(cmds->name_heredoc);
		ft_lstclear(&cmds->contents, free);
		free(cmds);
		cmds = NULL;
	}
}

void	free_cmds_intels_list(t_csi **head)
{
	t_csi	*tmp;

	while (*head)
	{
		tmp = (*head)->next;
		free_cmds_intels(*head);
		*head = tmp;
	}
	*head = NULL;
	tmp = NULL;
}
