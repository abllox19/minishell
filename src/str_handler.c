/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   str_handler.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idioumas <idioumas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/26 18:34:19 by idioumas          #+#    #+#             */
/*   Updated: 2025/02/26 18:57:37 by idioumas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

char	*ft_str_add_word(char *str1, char *append)
{
	char	*ret;
	char	*tmp;

	tmp = NULL;
	if (!str1 || str1[0] == '\0')
		return (append);
	if (append != NULL)
		tmp = ft_strjoin(str1, " ");
	ret = ft_strjoin(tmp, append);
	free(tmp);
	free(str1);
	free(append);
	return (ret);
}

int	words_counts(char *str)
{
	int	i;
	int	wc;

	if (!str || str[0] == '\0')
	{
		return (0);
	}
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

int	ft_count_elmts(char **lst_str)
{
	int	i;

	i = 0;
	if (!lst_str || !(*lst_str))
		return (0);
	while (lst_str[i])
		i++;
	return (i);
}

int	istattycheck(void)
{
	if (!isatty(STDIN_FILENO))
		exit(1);
	return (0);
}
