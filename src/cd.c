/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asoumare <asoumare@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/24 21:51:04 by asoumare          #+#    #+#             */
/*   Updated: 2025/02/27 20:23:54 by asoumare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

char	*sheach_env(char *s, t_list *env)
{
	int		i;

	i = strlen(s);
	while (env)
	{
		if (ft_strncmp(env->content, s, i) == 0)
			return (&env->content[i]);
		env = env->next;
	}
	printf("cd : HOME not set\n");
	return ("");
}

void	pwd(t_list *env)
{
	char	cwd[1024];
	char	*pwd;

	pwd = getcwd(cwd, sizeof(cwd));
	while (env && ft_strncmp("PWD=", env->content, 4) != 0)
		env = env->next;
	if (!env)
		return ;
	if (pwd)
	{
		free(env->content);
		env->content = ft_strjoin("PWD=", pwd);
	}
}

void	chdir_checking(char *src, t_stock *slack)
{
	if (chdir(src) == -1)
	{
		perror(src);
		slack->e_code = 1;
	}
	else
		slack->e_code = 0;
}

char	*cd(char *src, t_stock *slack)
{
	char	cwd[1024];
	int		i;
	char	*str;
	char	*check;	

	memset(cwd, 1, sizeof(cwd));
	str = NULL;
	slack->e_code = 0;
	if (ft_strlen(src) != 0)
		str = ft_strjoin("/", src);
	check = ft_strjoin(getcwd(cwd, sizeof(cwd)), str);
	if (!check)
		check = ft_strdup("");
	i = access(check, F_OK);
	if (src[0] == 0 || cwd[0] == '\0')
		chdir(sheach_env("HOME=", slack->env));
	else if (src[0] == '/')
		chdir_checking(src, slack);
	else if (i != -1)
		chdir_checking(check, slack);
	else
		slack->e_code = printf("cd : No such file or directory\n") - 30;
	return (free(check), free(str), getcwd(cwd, sizeof(cwd)));
}
