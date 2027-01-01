/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_split.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asoumare <asoumare@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/04 20:23:25 by asoumare          #+#    #+#             */
/*   Updated: 2025/01/07 21:59:38 by asoumare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

size_t	count_cmd(char const *s)
{
	size_t	words;
	size_t	i;
	int		s_cote;
	int		d_cote;

	words = 0;
	i = 0;
	s_cote = 0;
	d_cote = 0;
	while (s[i])
	{
		if (s[i] == '\'' && !d_cote)
			s_cote = !s_cote;
		else if (s[i] == '"' && !s_cote)
			d_cote = !d_cote;
		if (s[i] != '|' && (s[i + 1] == '|'
				|| s[i + 1] == '\0') && !s_cote && !d_cote)
			words++;
		i++;
	}
	return (words);
}

size_t	strlen_pipe(char const *s)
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
		else if (s[i] == '|' && !s_cote && !d_cote)
			break ;
		i++;
	}
	return (i);
}

char	*write_tab(char const *s, int len)
{
	size_t	i;
	char	*new;

	if (!s || len < 0)
		return (NULL);
	new = malloc(sizeof(char) * (len + 1));
	if (!new)
		return (NULL);
	i = 0;
	while (i < (size_t)len && s[i])
	{
		new[i] = s[i];
		i++;
	}
	new[i] = '\0';
	return (new);
}

char	**ft_split_cmd(char const *s)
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
	words = count_cmd(s);
	tab = malloc(sizeof(char *) * (words + 1));
	if (!tab)
		return (NULL);
	while (i < words)
	{
		while (s[cursor] == '|')
			return (NULL);
		len = strlen_pipe(&s[cursor]);
		tab[i] = write_tab(&s[cursor], len);
		cursor += (len + 1);
		i++;
	}
	tab[i] = NULL;
	return (tab);
}
