/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asoumare <asoumare@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/07 22:32:17 by asoumare          #+#    #+#             */
/*   Updated: 2025/01/15 21:41:54 by asoumare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

int	parse_pipe(const char *str)
{
	int	i;

	i = 1;
	while (str[i] == ' ' || str[i] == '\t')
		i++;
	if (str[i] == '|' || str[i] == '\0')
		return (0);
	return (1);
}

int	parse_redir(const char *str)
{
	int	i;

	i = 1;
	if (str[i] == '>' || str[i] == '<')
	{
		if (str[i] == str[0])
			i++;
		else
			return (0);
	}
	while (str[i] == ' ' || str[i] == '\t')
		i++;
	if (str[i] == '|' || str[i] == '\0' || str[i] == '>' || str[i] == '<')
		return (0);
	return (1);
}

int	parse(const char *str)
{
	int	i;

	i = 0;
	while (str[i] == ' ' || str[i] == '\t')
		i++;
	if (str[i] == '|')
		return (0);
	while (str[i])
	{
		if (str[i] == '|')
		{
			if (!parse_pipe(&str[i++]))
				return (0);
			else
				parse(&str[i]);
		}
		else if ((str[i] == '>' || str[i] == '<') && !parse_redir(&str[i]))
			return (0);
		i++;
	}
	return (i);
}
