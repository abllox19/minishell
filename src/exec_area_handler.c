/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_area_handler.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idioumas <idioumas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/25 19:49:43 by idioumas          #+#    #+#             */
/*   Updated: 2025/02/27 11:12:04 by idioumas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	handle_execve(char *cmd, char ***cos, t_stock *intel, int *out_code)
{
	execve(cmd, *cos, intel->s_env);
	*out_code = 126;
}

void	handle_directory_check(char *cmd, int *out_code)
{
	struct stat		path_stat;
	int				is_directory;

	is_directory = stat(cmd, &path_stat);
	if (ft_strncmp(cmd, ".", 2) == 0)
		print_context("filename argument required\n", 2);
	else if (is_directory == 0)
	{
		print_context(cmd, 2);
		print_context(" : Is directory\n", 2);
		*out_code = 126;
	}
}

int	init_cmd(char ***cos, t_stock *intel, char **cmd, int *cmd_bi)
{
	*cmd_bi = 0;
	if (!cos)
	{
		free_intel(intel);
		return (0);
	}
	if ((*cos))
	{
		*cmd_bi = display_built_in(*cos, intel);
		*cmd = set_cmd(intel, (*cos)[0], cmd_bi);
	}
	return (1);
}
