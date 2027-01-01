/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   plus.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idioumas <idioumas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/02 21:58:38 by asoumare          #+#    #+#             */
/*   Updated: 2025/02/27 10:20:50 by idioumas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

int	sig_event(void)
{
	return (EXIT_SUCCESS);
}

void	last_free(t_stock *intel)
{
	free(intel->child_pid);
	ft_free_tab(intel->s_env);
	ft_free_tab(intel->cmd_x);
	ft_lstclear(&(intel->lst_redir), free);
}

void	end_of_process(int *fd, char **path, t_stock *intel, pid_t *pid)
{
	int	i;
	int	status;

	i = 0;
	status = 0;
	close(fd[1]);
	close(fd[0]);
	while (i < intel->n_cmd)
	{
		waitpid(pid[i], &status, 0);
		if (WIFEXITED(status))
			intel->e_code = WEXITSTATUS(status);
		else if (WIFSIGNALED(status))
			intel->e_code = 128 + WTERMSIG(status);
		else if (WIFSTOPPED(status))
			intel->e_code = 128 + WSTOPSIG(status);
		if (intel->e_code == 128 + SIGINT)
			intel->signaled = 128 + SIGINT;
		else if (intel->e_code == 128 + SIGQUIT)
			intel->signaled = 128 + SIGQUIT;
		i++;
	}
	last_free(intel);
	ft_free_tab(path);
}

int	check(char *str, t_stock *slack, int *flag)
{
	int	i;

	i = 0;
	*flag = 0;
	if (!isalpha(str[i]) && str[i] != '_')
	{
		slack->e_code = 1;
		*flag = 1;
		return (0);
	}
	while (str[i])
	{
		if (isalnum(str[i]) || str[i] == '_')
			i++;
		else if (str[i] == '=')
			return (1);
		else
		{
			slack->e_code = 1;
			*flag = 1;
			return (0);
		}
	}
	return (0);
}

size_t	ft_cotelen(const char *str)
{
	size_t	i;
	int		single_cote;
	int		double_cote;

	i = 0;
	single_cote = 0;
	double_cote = 0;
	while (str[i] == ' ' || str[i] == '\t')
		i++;
	if (str[i] == '\0')
		return (0);
	while (str[i] != '\0')
	{
		if (str[i] == '\'' && double_cote == 0)
			single_cote = !single_cote;
		else if (str[i] == '"' && single_cote == 0)
			double_cote = !double_cote;
		i++;
	}
	if (single_cote || double_cote)
	{
		ft_printf("Error : opening quote.\n");
		return (0);
	}
	return (1);
}
