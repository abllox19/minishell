/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_built_in_handler_next.c                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idioumas <idioumas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/25 18:50:28 by idioumas          #+#    #+#             */
/*   Updated: 2025/02/27 10:21:46 by idioumas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	close_area(t_stock *intel, t_csi **lst, int *fd)
{
	close(fd[0]);
	close(fd[1]);
	close_shell(intel, lst);
}

void	print_pwd(char **env)
{
	int		i;

	i = 0;
	while (env[i])
	{
		if (ft_strnstr(env[i], "PWD=", 4))
		{
			printf("%s\n", env[i] + 4);
			return ;
		}
		i++;
	}
	print_context("Cannot find the path\n", 2);
}

int	handle_unset_check(char **cmd, t_stock *intel)
{
	if (cmd[1])
	{
		intel->env = unset(intel, cmd);
		return (1);
	}
	else
	{
		intel->e_code = 1;
		return (0);
	}
}

int	handle_echo_check(t_stock *intel)
{
	intel->display = 1;
	return (1);
}

int	check_display_built_in(char **cmd, t_stock *it, t_csi **lt, int *fd)
{
	int	nb_worlds;

	if (!cmd || !(*cmd))
		return (0);
	nb_worlds = ft_str_tab_len(cmd);
	if (ft_strncmp("pwd", cmd[0], 100) == 0)
		handle_pwd_check(cmd, it);
	else if (ft_strncmp(cmd[0], "export", 100) == 0)
		handle_export_check(cmd, it);
	else if (ft_strncmp(cmd[0], "env", 100) == 0)
		handle_env_check(cmd, it);
	else if (ft_strncmp("echo", cmd[0], 100) == 0)
		return (handle_echo_check(it));
	else if (ft_strncmp("unset", cmd[0], 100) == 0)
	{
		if (!handle_unset_check(cmd, it))
			return (0);
	}
	else if (ft_strncmp(cmd[0], "cd", 100) == 0)
		handle_cd_check(cmd, it, nb_worlds);
	else if (ft_strncmp(cmd[0], "exit", 5) == 0 && it->n_cmd == 1)
		handle_exit_check(cmd, it, lt, fd);
	else
		return (0);
	return (it->e_code);
}
