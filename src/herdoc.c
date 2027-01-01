/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   herdoc.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asoumare <asoumare@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/25 23:25:00 by asoumare          #+#    #+#             */
/*   Updated: 2025/02/25 23:26:59 by asoumare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

char	*hdoc(char *eof)
{
	char	*read;
	char	*ret;
	char	*tmp;
	char	*rl;

	ret = ft_strdup("");
	while (g_signal == 0)
	{
		read = readline("heredoc> ");
		if (g_signal != 0)
			return (free(ret), NULL);
		if (read && ft_strlen(read) > 0 && ft_strncmp(read, eof, 10000) == 0)
			break ;
		rl = ft_strjoin(read, "\n");
		tmp = ft_strjoin(ret, rl);
		if (!rl || !tmp)
			return (free(rl), free(tmp), free(ret), free(read), NULL);
		free(rl);
		free(ret);
		free(read);
		read = NULL;
		ret = tmp;
	}
	free(read);
	return (ret);
}

void	handle_heredoc(char **cmd, t_csi *tmp, int *i)
{
	if (tmp->heredoc == 1)
	{
		free(tmp->hcontent);
		tmp->hcontent = NULL;
	}
	tmp->heredoc = 1;
	if (cmd[*i][2] != '\0')
	{
		tmp->hcontent = hdoc(cmd[*i] + 2);
		(*i)--;
	}
	else
		tmp->hcontent = hdoc(cmd[*i + 1]);
}

int	process_heredoc(char **cmd, t_csi *tmp, int *i, t_csi **lst)
{
	handle_heredoc(cmd, tmp, i);
	if (tmp->hcontent == NULL)
	{
		if (lst)
			free_cmds_intels_list(lst);
		free_cmds_intels_list(&tmp);
		(*i)++;
		return (EXIT_FAILURE);
	}
	return (EXIT_SUCCESS);
}

int	check_heredoc(char **cmd, t_csi **lst)
{
	int				i;
	t_csi			*tmp;

	i = 0;
	tmp = malloc(sizeof(t_csi));
	if (!tmp)
		return (EXIT_FAILURE);
	ft_bzero(tmp, sizeof(t_csi));
	while (cmd[i])
	{
		if (words_count(cmd[i]) == 1 && ft_strncmp(cmd[i], "<<", 2) == 0)
		{
			if (process_heredoc(cmd, tmp, &i, lst) == EXIT_FAILURE)
				return (EXIT_FAILURE);
			i += 1;
		}
		else
			ft_str_add_list(&(tmp->contents), ft_strdup(cmd[i]));
		i++;
	}
	intel_lstadd_back(lst, tmp);
	return (EXIT_SUCCESS);
}
