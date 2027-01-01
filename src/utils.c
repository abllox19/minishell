/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asoumare <asoumare@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/25 20:39:08 by asoumare          #+#    #+#             */
/*   Updated: 2025/02/21 16:48:21 by asoumare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	ft_free_tab(char **tab)
{
	int	i;

	if (!tab)
		return ;
	i = 0;
	while (tab[i])
	{
		free(tab[i]);
		i++;
	}
	free(tab);
	tab = NULL;
}

int	ft_isdigit_str(char *c)
{
	int	i;

	i = 1;
	while (c[i])
	{
		if (c[i] >= '0' && c[i] <= '9')
			i++;
		else
			return (0);
	}
	return (1);
}

int	ft_cont_line_cmd(char ***cmd)
{
	int	i;

	if (!cmd)
		return (0);
	i = 0;
	while (cmd[i])
		i++;
	return (i);
}

void	ft_free_cmd(char ***cmd)
{
	int	i;

	if (!cmd)
		return ;
	i = 0;
	while (cmd[i])
		ft_free_tab(cmd[i++]);
	free(cmd);
	cmd = NULL;
}

ssize_t	print_context(char *str, int fd)
{
	int	size;
	int	v_ret;

	size = ft_strlen(str);
	v_ret = write(fd, str, size);
	return (v_ret);
}
