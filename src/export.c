/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idioumas <idioumas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/27 18:18:45 by asoumare          #+#    #+#             */
/*   Updated: 2025/02/27 10:22:31 by idioumas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

int	remplace(t_list *current, char *str)
{
	free(current->content);
	current->content = strdup(str);
	return (1);
}

void	export(char **str, t_stock *slack)
{
	int		i;
	int		j;
	t_list	*current;

	i = 1;
	while (str[i])
	{
		if (check(str[i], slack, &slack->pipex))
		{
			current = slack->env;
			j = 0;
			while (current)
			{
				if (strncmp(str[i], current->content,
						ft_motlen_ex(str[i])) == 0)
					j += remplace(current, str[i]);
				current = current->next;
			}
			if (j == 0)
				ft_lstadd_back(&slack->env, ft_lstnew(strdup(str[i])));
		}
		i++;
	}
	if (slack->pipex)
		printf("not a valid identifier !\n");
}

t_list	*delnode(t_list *env, t_list *prev, t_list *current)
{
	if (!prev)
		env = current->next;
	else
		prev->next = current->next;
	free(current->content);
	free(current);
	return (env);
}

t_list	*sunset(char **str, t_stock *slack)
{
	int		i;
	t_list	*current;
	t_list	*prev;
	t_list	*env;

	i = 0;
	env = slack->env;
	while (str[i])
	{
		current = env;
		prev = NULL;
		while (current)
		{
			if (strncmp(str[i], current->content, ft_strlen(str[i])) == 0
				&& current->content[ft_strlen(str[i])] == '=')
			{
				env = delnode(env, prev, current);
				break ;
			}
			prev = current;
			current = current->next;
		}
		i++;
	}
	return (env);
}

t_list	*unset(t_stock *slack, char **str)
{
	int	flag;
	int	i;

	i = 0;
	flag = 0;
	if (!slack->env || str[1] == 0)
	{
		slack->e_code = 1;
		return (slack->env);
	}
	while (str[i])
		check(str[i++], slack, &flag);
	if (flag)
		printf("not a valid identifier !\n");
	else
		slack->e_code = 0;
	return (sunset(str, slack));
}
