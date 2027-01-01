/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lst_ultils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asoumare <asoumare@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/25 20:54:30 by idioumas          #+#    #+#             */
/*   Updated: 2025/02/25 23:30:29 by asoumare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

char	**lst_to_str(t_list *env)
{
	int		size;
	char	**ret;
	t_list	*tmp;
	int		i;

	i = 0;
	ret = NULL;
	size = ft_lstsize(env);
	if (size == 0)
		return (NULL);
	ret = malloc(sizeof(char *) * (size + 1));
	if (!ret)
		return (NULL);
	ret[size] = NULL;
	tmp = env;
	while (i < size)
	{
		ret[i] = ft_strdup(tmp->content);
		if (ret[i] == NULL)
			return (ft_free_tab(ret), NULL);
		tmp = tmp->next;
		i++;
	}
	return (ret);
}

t_csi	*intel_lstnew(void)
{
	t_csi	*new;

	new = malloc(sizeof(t_csi));
	if (!new)
		return (NULL);
	new->hcontent = 0;
	new->next = NULL;
	return (new);
}

t_list	*new_env(void)
{
	t_list	*env;
	char	bufferpath[1024];
	char	*pwd;
	char	*shlv;

	if (getcwd(bufferpath, sizeof(bufferpath)) == NULL)
		return (NULL);
	pwd = ft_strjoin("PWD=", bufferpath);
	if (!pwd)
		return (NULL);
	shlv = ft_strdup("SHLVL=1");
	if (!shlv)
		return (NULL);
	env = ft_lstnew(pwd);
	if (!env)
	{
		free(pwd);
		free(shlv);
	}
	ft_lstadd_back(&env, ft_lstnew(shlv));
	return (env);
}

char	*lvl_up(char *shlvl)
{
	char	*clvl;
	char	*ret;
	int		number;

	number = ft_atoi((shlvl) + 6);
	if (number == 0)
		clvl = ft_itoa(0);
	else
		clvl = ft_itoa(ft_atoi((shlvl) + 6) + 1);
	if (!clvl)
		return (NULL);
	ret = ft_strjoin("SHLVL=", clvl);
	free(clvl);
	if (!ret)
		return (NULL);
	return (ret);
}

t_list	*load_env(char **env)
{
	t_list	*lst;
	int		i;

	i = 0;
	if (!(env[0]))
		return (new_env());
	while (env[i])
	{
		if (ft_strncmp("SHLVL=", env[i], 6) != 0)
		{
			if (i == 0)
				lst = ft_lstnew(ft_strdup(env[i]));
			else
				ft_lstadd_back(&lst, ft_lstnew(ft_strdup(env[i])));
		}
		else
		{
			if (i == 0)
				lst = ft_lstnew(lvl_up(env[i]));
			else
				ft_lstadd_back(&lst, ft_lstnew(lvl_up(env[i])));
		}
		i++;
	}
	return (lst);
}
