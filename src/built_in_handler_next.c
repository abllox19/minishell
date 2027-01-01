/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   built_in_handler_next.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idioumas <idioumas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/25 16:57:27 by idioumas          #+#    #+#             */
/*   Updated: 2025/02/27 16:04:30 by idioumas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	handle_pwd_next(char **cmd, t_stock *intel)
{
	if (!cmd[1])
		print_pwd(intel->s_env);
	else
		print_context("pwd: too many arguments\n", 2);
}

void	handle_export_next(t_stock *intel)
{
	char	**export_contant;

	if (intel->display == 1)
	{
		export_contant = sort_env(intel->env);
		printenv(export_contant, 1);
		ft_free_tab(export_contant);
	}
}

void	handle_env_next(t_stock *intel)
{
	char	*str;

	if (intel->display)
		printenv(intel->s_env, 0);
	else
	{
		str = build_and_search(intel->path, intel->cmd_x[1]);
		if (str && access(str, X_OK) != -1)
			execve(str, intel->cmd_x + 1, intel->s_env);
		perror(str);
		intel->e_code = 127;
		free(str);
	}
}

void	handle_echo_next(char **cmd, t_stock *intel)
{
	intel->e_code = echo(cmd);
}

void	handle_unset_next(char **cmd, t_stock *intel)
{
	if (!cmd[1])
	{
		print_context("unset: not enough arguments\n", 2);
		intel->e_code = 1;
	}
}
