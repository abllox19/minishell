/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expend.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idioumas <idioumas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/18 22:07:12 by asoumare          #+#    #+#             */
/*   Updated: 2025/02/25 16:50:26 by idioumas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

char	*sprint(char *result, char c)
{
	char	*tmp;

	tmp = result;
	result = malloc(strlen(tmp) + 2);
	sprintf(result, "%s%c", tmp, c);
	free(tmp);
	return (result);
}

char	*expand_variable(const char *str, t_list *env, size_t *x)
{
	size_t	var_len;
	char	*key;
	t_list	*env_ptr;
	char	*value;

	var_len = ft_motlen(&str[*x]);
	key = strndup(&str[*x], var_len);
	if (!key)
		return (NULL);
	env_ptr = env;
	while (env_ptr)
	{
		if (strncmp(key, env_ptr->content, var_len) == 0
			&& env_ptr->content[var_len] == '=')
		{
			value = &env_ptr->content[var_len + 1];
			free(key);
			*x += var_len -1;
			return (ft_strdup(value));
		}
		env_ptr = env_ptr->next;
	}
	*x += ft_strlen(key) -1;
	free(key);
	return (ft_strdup(""));
}

void	pars_plus(const char *src, char *result)
{
	int		i;
	int		s_cote;
	int		d_cote;

	s_cote = 0;
	d_cote = 0;
	i = 0;
	while (src[i])
	{
		if (src[i] == '\'' && !d_cote)
			s_cote = !s_cote;
		else if (src[i] == '"' && !s_cote)
			d_cote = !d_cote;
		if (src[i] == ' ' && !s_cote && !d_cote)
		{
			while (src[i] == ' ' || src[i] == '\t')
				i++;
			if (src[i] == '\0')
				break ;
			result = sprint(result, ' ');
		}
		else
			result = sprint(result, src[i++]);
	}
}

char	*pars(const char *src)
{
	char	*result;
	int		i;

	i = 0;
	result = ft_strdup("");
	while (src[i] == ' ' || src[i] == '\t')
		i++;
	pars_plus(src, result);
	return (result);
}

char	***expend(const char *src, t_stock *slack)
{
	t_stock	stock;
	char	**str;
	char	***result;
	char	**parsed;

	parsed = NULL;
	ft_bzero(&stock, sizeof(stock));
	slack->n_cmd = count_cmd(src);
	if (!ex_check(src, slack))
		return (NULL);
	result = malloc(sizeof(char **) * (slack->n_cmd + 1));
	if (!result)
		return (NULL);
	str = ft_split_cmd(src);
	if (!str)
	{
		free(result);
		return (NULL);
	}
	return (ex_build(str, parsed, result, slack));
}
