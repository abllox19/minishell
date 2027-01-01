/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expend_next.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idioumas <idioumas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/03 20:01:12 by asoumare          #+#    #+#             */
/*   Updated: 2025/02/27 10:22:32 by idioumas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

int	ex_check(const char *src, t_stock *slack)
{
	if (!ft_cotelen(src))
		return (0);
	if (!parse(src))
	{
		printf("syntax error near unexpected token\n");
		slack->e_code = 2;
		return (0);
	}
	return (1);
}

void	write_variable(size_t *x, t_stock *slack, char *parsed, char **result)
{
	char	*tmp;
	char	*expanded;

	(*x)++;
	if (parsed[*x] == '?')
		expanded = ft_itoa(slack->e_code);
	else
		expanded = expand_variable(parsed, slack->env, x);
	if (!expanded)
		return ;
	tmp = *result;
	*result = ft_strjoin(tmp, expanded);
	free(tmp);
	free(expanded);
}

void	write_in_build(char **parsed, t_stock *slack, char **result, size_t j)
{
	t_stock		stock;
	size_t		x;

	x = 0;
	ft_bzero(&stock, sizeof(stock));
	if (!result[j])
		result[j] = ft_strdup("");
	while (parsed[j][x])
	{
		if (parsed[j][x] == '\'' && !stock.double_cote)
			stock.simple_cote = !stock.simple_cote;
		else if (parsed[j][x] == '"' && !stock.simple_cote)
			stock.double_cote = !stock.double_cote;
		else if (parsed[j][x] == '$' && parsed[j][x + 1]
				&& parsed[j][x + 1] != ' ' && stock.simple_cote == 0)
			write_variable(&x, slack, parsed[j], &result[j]);
		else
			result[j] = sprint(result[j], parsed[j][x]);
		x++;
	}
}

void	build_plus(char **parsed, char **result, t_stock *slack)
{
	size_t		j;

	j = 0;
	while (parsed[j])
	{
		result[j] = ft_strdup("");
		if (!result[j])
			break ;
		write_in_build(parsed, slack, result, j);
		j++;
	}
	result[j] = NULL;
	ft_free_tab(parsed);
}

char	***ex_build(char **str, char **parsed, char ***result, t_stock *slack)
{
	int			len;

	len = 0;
	while (str[len] && len < slack->n_cmd)
	{
		parsed = ft_split_world(str[len]);
		if (!parsed)
			break ;
		result[len] = malloc(sizeof(char *) * (count_worlds_cmd(str[len]) + 1));
		if (!result[len])
		{
			ft_free_tab(parsed);
			break ;
		}
		build_plus(parsed, result[len], slack);
		len++;
	}
	result[len] = NULL;
	ft_free_tab(str);
	return (result);
}
