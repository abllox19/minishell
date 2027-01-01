/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asoumare <asoumare@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/25 20:55:56 by asoumare          #+#    #+#             */
/*   Updated: 2025/02/22 20:44:28 by asoumare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

int	option(char *str)
{
	int	i;

	i = 1;
	if (str[0] != '-')
		return (0);
	if (str[1] != 'n')
		return (0);
	while (str[i] == 'n')
		i++;
	if (str[i] == '\0')
		return (1);
	else
		return (0);
}

int	echo(char **str)
{
	int	i;
	int	flague;

	i = 1;
	if (str[1] == NULL)
	{
		printf("\n");
		return (0);
	}
	while (str[i] && option(str[i]))
		i++;
	flague = option(str[1]);
	if (str[i] == NULL)
		return (0);
	printf("%s", str[i++]);
	while (str[i])
		printf(" %s", str[i++]);
	if (flague == 0)
		printf("\n");
	return (0);
}
