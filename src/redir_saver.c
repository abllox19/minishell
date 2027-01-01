/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redir_saver.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idioumas <idioumas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/26 18:41:52 by idioumas          #+#    #+#             */
/*   Updated: 2025/02/26 18:58:32 by idioumas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	handle_append_redirection(t_list **infor_redir, t_list *cmds)
{
	if ((cmds->content + 2)[0] != '\0')
		ft_lstadd_back(infor_redir, ft_lstnew(ft_strdup(cmds->content)));
	else if (cmds->next && cmds->content)
		ft_lstadd_back(infor_redir, ft_lstnew(ft_strjoin(cmds->content,
					cmds->next->content)));
}

void	handle_input_output_redirection(t_list **infor_redir, t_list *cmds)
{
	if ((cmds->content + 1)[0] != '\0')
		ft_lstadd_back(infor_redir, ft_lstnew(ft_strdup(cmds->content)));
	else if (cmds->next && cmds->content)
		ft_lstadd_back(infor_redir, ft_lstnew(ft_strjoin(cmds->content,
					cmds->next->content)));
}

int	process_redirection(t_list *cmds, t_list **infor_redir, t_list **ret)
{
	if (ft_strncmp(cmds->content, ">>", 2) == 0)
	{
		handle_append_redirection(infor_redir, cmds);
		if (cmds->next && (cmds->content + 2)[0] == '\0')
			return (1);
		return (0);
	}
	else if (ft_strncmp(cmds->content, ">", 1) == 0
		|| ft_strncmp(cmds->content, "<", 1) == 0)
	{
		handle_input_output_redirection(infor_redir, cmds);
		if (cmds->next && (cmds->content + 1)[0] == '\0')
			return (1);
		return (0);
	}
	ft_lstadd_back(ret, ft_lstnew(ft_strdup(cmds->content)));
	return (0);
}

void	save_redir(t_list *cmds, t_stock *intel)
{
	t_list	*ret;
	t_list	*infor_redir;
	char	**sstr;

	infor_redir = NULL;
	intel->redir = 0;
	ret = NULL;
	while (cmds)
	{
		if (words_counts(cmds->content) == 1)
		{
			intel->redir = 1;
			if (process_redirection(cmds, &infor_redir, &ret))
				cmds = cmds->next;
		}
		else
			ft_lstadd_back(&ret, ft_lstnew(ft_strdup(cmds->content)));
		cmds = cmds->next;
	}
	sstr = lst_to_str(ret);
	ft_lstclear(&ret, free);
	intel->cmd_x = sstr;
	intel->lst_redir = infor_redir;
}
