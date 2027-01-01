/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asoumare <asoumare@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/18 17:46:40 by idioumas          #+#    #+#             */
/*   Updated: 2025/02/27 20:24:56 by asoumare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

int	g_signal;

int	init_slack(t_stock **slack, char **env)
{
	*slack = (t_stock *)malloc(sizeof(t_stock));
	if (!*slack)
		return (0);
	(*slack)->double_cote = 0;
	(*slack)->simple_cote = 0;
	(*slack)->e_code = 0;
	(*slack)->env = load_env(env);
	(*slack)->signaled = 0;
	(*slack)->display = 0;
	(*slack)->pipex = 0;
	(*slack)->cmd_x = NULL;
	(*slack)->redir = 0;
	(*slack)->child_pid = NULL;
	(*slack)->head_intel_lst = NULL;
	return (1);
}

int	words_count(char *str)
{
	int	i;
	int	wc;

	if (!str || str[0] == '\0')
		return (0);
	wc = 0;
	i = 0;
	while (str[i] && (str[i] == ' ' || str[i] == '\t' || str[i] == '\n'))
		i++;
	while (str[i] != '\0')
	{
		if (str[i] != ' ' && str[i] != '\t' && str[i] != '\n')
		{
			wc++;
			while (str[i] && str[i] != ' ' && str[i] != '\t' && str[i] != '\n')
				i++;
		}
		else
			i++;
	}
	return (wc);
}

t_csi	*intel_lstlast(t_csi *lst)
{
	while (lst && lst->next)
		lst = lst->next;
	return (lst);
}

void	intel_lstadd_back(t_csi **alst, t_csi *new)
{
	if (!alst || !new)
		return ;
	if (*alst)
		intel_lstlast(*alst)->next = new;
	else
		*alst = new;
}

int	main(int nargs, char **args, char **enve)
{
	t_stock			*stock;
	char			*input;
	t_csi			*lst;

	istattycheck();
	signal(SIGQUIT, SIG_IGN);
	if (!init_slack(&stock, enve))
		return (1);
	while (1)
	{
		initialize_shell(stock, nargs, args);
		input = readline("minishell> ");
		if (g_signal != 0)
			stock->e_code = g_signal;
		else if (!input)
			cleanup_and_exit(stock);
		else if (process_command(input, stock, &lst))
		{
			if (stock->n_cmd != 0)
				pipex(stock, lst);
			handle_signal_status(stock);
			ft_free_cmd(stock->cmd);
		}
	}
	return (0);
}
