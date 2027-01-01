/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_env.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asoumare <asoumare@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/17 21:15:56 by asoumare          #+#    #+#             */
/*   Updated: 2025/01/30 19:54:24 by asoumare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	printenv(char **env, int f)
{
	int	i;

	i = 0;
	if (f == 0)
	{
		while (env[i])
		{
			printf("%s\n", env[i]);
			i++;
		}
	}
	else
	{
		while (env[i])
		{
			printf("export %s\n", env[i]);
			i++;
		}
	}
}

char	**sort_env(t_list *env)
{
	char	**sort_env;
	char	*tmp;
	int		i;
	int		cursor;

	sort_env = lst_to_str(env);
	i = 0;
	while (sort_env[i])
	{
		cursor = i + 1;
		while (sort_env[cursor])
		{
			if (strcmp(sort_env[cursor], sort_env[i]) < 0)
			{
				tmp = sort_env[cursor];
				sort_env[cursor] = sort_env[i];
				sort_env[i] = tmp;
			}
			cursor++;
		}
		i++;
	}
	return (sort_env);
}
