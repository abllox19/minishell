/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_built_in_handler.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idioumas <idioumas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/25 17:48:32 by idioumas          #+#    #+#             */
/*   Updated: 2025/02/27 16:05:32 by idioumas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	handle_pwd_check(char **cmd, t_stock *intel)
{
	if (!cmd[1])
	{
		intel->e_code = 0;
		intel->display = 1;
	}
	else
		intel->e_code = 1;
}

void	handle_export_check(char **cmd, t_stock *intel)
{
	int	nb_worlds;

	nb_worlds = ft_str_tab_len(cmd);
	intel->e_code = 0;
	if (nb_worlds == 1)
		intel->display = 1;
	else
	{
		export(cmd, intel);
		intel->display = 2;
	}
}

void	handle_env_check(char **cmd, t_stock *intel)
{
	int	i;

	i = 0;
	while (cmd[i] && ft_strncmp(cmd[i], "env", 4) == 0)
		i++;
	if (!cmd[i])
	{
		intel->e_code = 0;
		intel->display = 1;
	}
	else
	{
		intel->e_code = 1;
		intel->display = 0;
	}
}

void	handle_cd_check(char **cmd, t_stock *intel, int nb_worlds)
{
	intel->e_code = 0;
	if (nb_worlds == 1)
	{
		cd("\0", intel);
		pwd(intel->env);
	}
	else if (nb_worlds == 2)
	{
		cd(cmd[1], intel);
		pwd(intel->env);
	}
	else
	{
		print_context("cd: too many arguments\n", 2);
		intel->e_code = 1;
	}
}

void	handle_exit_check(char **cmd, t_stock *it, t_csi **lst, int *fd)
{
	long	num;
	int		nb_worlds;

	nb_worlds = ft_str_tab_len(cmd);
	if (cmd[1] == 0)
		it->e_code = 0;
	else if (nb_worlds == 2 || !ft_isdigit_str(cmd[1]))
	{
		num = ft_atol(cmd[1]);
		if (!ft_isdigit_str(cmd[1]) || num > INT_MAX || num < INT_MIN)
		{
			it->e_code = (printf("exit: numeric argument required\n") * 0) + 2;
			close_area(it, lst, fd);
			return ;
		}
		else
			it->e_code = ft_atoi(cmd[1]) % 256;
	}
	else if (cmd[2] != 0)
	{
		printf("too many argument !\n");
		it->e_code = 1;
		return ;
	}
	close_area(it, lst, fd);
}
