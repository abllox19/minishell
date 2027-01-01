/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_next.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asoumare <asoumare@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/15 21:46:02 by asoumare          #+#    #+#             */
/*   Updated: 2025/02/21 16:50:13 by asoumare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

int	ft_count_lines(char ***cmd)
{
	int	i;

	if (!cmd)
		return (0);
	i = 0;
	while (cmd[i])
		i++;
	return (i);
}

size_t	ft_count_words(char ***map)
{
	size_t	count;

	count = 0;
	while (**map != NULL)
	{
		count++;
		map++;
	}
	return (count);
}

size_t	ft_motlen_ex(const char *str)
{
	size_t	i;

	i = 1;
	while (str[i] != '=')
		i++;
	return (i);
}

int	ft_str_tab_len(char **str)
{
	int	i;

	i = 0;
	while (str[i])
		i++;
	return (i);
}

size_t	ft_motlen(const char *str)
{
	size_t	i;

	i = 0;
	while (str[i] != '\0' && str[i] != ' '
		&& str[i] != '\'' && str[i] != '"' && str[i] != '$')
		i++;
	return (i);
}
