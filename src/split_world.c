/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   split_world.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asoumare <asoumare@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/26 23:20:56 by asoumare          #+#    #+#             */
/*   Updated: 2025/01/08 00:32:23 by asoumare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

size_t	count_worlds_cmd(char const *s)
{
	size_t	words;
	size_t	i;
	int		s_cote;
	int		d_cote;

	words = 0;
	s_cote = 0;
	d_cote = 0;
	i = 0;
	while (s[i])
	{
		if (s[i] == '\'' && !d_cote)
			s_cote = !s_cote;
		else if (s[i] == '"' && !s_cote)
			d_cote = !d_cote;
		if (s[i] != ' ' && s[i] != '\t' && (s[i + 1] == ' '
				|| s[i + 1] == '\t' || s[i + 1] == '\0') && !s_cote && !d_cote)
			words++;
		i++;
	}
	return (words);
}

size_t	strlen_world(char const *s)
{
	size_t	i;
	int		s_cote;
	int		d_cote;

	i = 0;
	s_cote = 0;
	d_cote = 0;
	while (s[i])
	{
		if (s[i] == '\'' && !d_cote)
			s_cote = !s_cote;
		else if (s[i] == '"' && !s_cote)
			d_cote = !d_cote;
		else if ((s[i] == ' ' || s[i] == '\t') && !s_cote && !d_cote)
			break ;
		i++;
	}
	return (i);
}

char	**ft_split_world(char const *s)
{
	size_t	words;
	char	**tab;
	size_t	cursor;
	size_t	i;
	int		len;

	cursor = 0;
	i = 0;
	if (!s)
		return (NULL);
	words = count_worlds_cmd(s);
	tab = malloc(sizeof(char *) * (words + 1));
	if (!tab)
		return (NULL);
	while (i < words)
	{
		while (s[cursor] == ' ' || s[cursor] == '\t')
			cursor++;
		len = strlen_world(&s[cursor]);
		tab[i] = write_tab(&s[cursor], len);
		cursor += (len + 1);
		i++;
	}
	tab[i] = NULL;
	return (tab);
}
