/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   align.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asoumare <asoumare@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/25 23:28:24 by asoumare          #+#    #+#             */
/*   Updated: 2025/02/25 23:31:08 by asoumare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	ft_str_add_list(t_list **lst, char *append)
{
	if (!append)
		return ;
	ft_lstadd_back(lst, ft_lstnew(ft_strdup(append)));
	free(append);
	append = NULL;
}

t_csi	*align(char ***cmds)
{
	int				i;
	t_csi			*lst;

	lst = NULL;
	i = 0;
	while (cmds[i])
	{
		if (check_heredoc(cmds[i], &lst) == EXIT_FAILURE)
			return (NULL);
		i++;
	}
	if (!lst)
		printf("Error\n");
	return (lst);
}

void	cleanup_and_exit(t_stock *stock)
{
	ft_lstclear(&(stock->env), free);
	free(stock);
	exit(0);
}

int	process_command(char *input, t_stock *stock, t_csi **lst)
{
	stock->cmd = expend(input, stock);
	if (!stock->cmd)
		return (0);
	add_history(input);
	*lst = align(stock->cmd);
	if (!(*lst))
	{
		ft_free_cmd(stock->cmd);
		if (g_signal != 0)
			stock->e_code = g_signal;
		else
			stock->e_code = 1;
		return (0);
	}
	return (1);
}
