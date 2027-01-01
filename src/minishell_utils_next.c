/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell_utils_next.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idioumas <idioumas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/01 22:47:02 by idioumas          #+#    #+#             */
/*   Updated: 2025/02/27 16:05:08 by idioumas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

char	**get_path(char **env)
{
	int		i;
	char	**path;

	i = 0;
	path = NULL;
	while (env[i])
	{
		if (ft_strnstr(env[i], "PATH=", 5))
		{
			path = ft_split(env[i] + 5, ':');
			if (!path)
			{
				ft_free_tab(path);
				return (NULL);
			}
			break ;
		}
		i++;
	}
	ft_free_tab(env);
	return (path);
}

char	*build_and_search(char **path, char *cmd)
{
	int		i;
	char	*parthial;
	char	*full;

	i = 0;
	while (path && path[i])
	{
		parthial = ft_strjoin(path[i], "/");
		if (!parthial)
		{
			free(parthial);
			return (NULL);
		}
		full = ft_strjoin(parthial, cmd);
		free(parthial);
		if (!full)
			return (NULL);
		i++;
		if (access(full, X_OK) != -1)
			return (full);
		free(full);
	}
	return (NULL);
}

char	*set_cmd(t_stock *intel, char *cmd, int *cmd_bi)
{
	char	*ret;

	if (cmd == NULL)
		return (NULL);
	if (access(cmd, X_OK) != -1)
		return (cmd);
	ret = build_and_search(intel->path, cmd);
	if (cmd[0] != '\0' && (ret || *cmd_bi))
		return (ret);
	print_context("Command not found : ", 2);
	print_context(cmd, 2);
	print_context("\n", 2);
	intel->e_code = 127;
	*cmd_bi = 2;
	free(ret);
	ret = NULL;
	return (ret);
}

int	display_built_in(char **cmd, t_stock *intel)
{
	if (!cmd)
	{
		print_context("cmd is nul\n", 2);
		return (1);
	}
	if (ft_strncmp("pwd", cmd[0], 100) == 0)
		handle_pwd_next(cmd, intel);
	else if (ft_strncmp(cmd[0], "export", 100) == 0 && intel->display)
		handle_export_next(intel);
	else if (ft_strncmp("env", cmd[0], 100) == 0)
		handle_env_next(intel);
	else if (ft_strncmp("echo", cmd[0], 100) == 0 && intel->display)
		handle_echo_next(cmd, intel);
	else if (ft_strncmp("unset", cmd[0], 100) == 0)
		handle_unset_next(cmd, intel);
	else if (ft_strncmp(cmd[0], "cd", 100) == 0)
		return (1);
	else if (ft_strncmp(cmd[0], "exit", 100) == 0)
		return (1);
	else
		return (0);
	return (1);
}

void	exec_cmd(char ***cos, t_stock *intel)
{
	char	*cmd;
	int		cmd_bi;
	int		out_code;

	out_code = 0;
	cmd = NULL;
	if (!init_cmd(cos, intel, &cmd, &cmd_bi))
		exit(1);
	if (!cmd)
	{
		free(cmd);
		cmd = NULL;
	}
	if (cmd && cmd_bi == 0)
		handle_execve(cmd, cos, intel, &out_code);
	if (cmd && cmd_bi == 0 && access(cmd, F_OK) == 0)
		handle_directory_check(cmd, &out_code);
	if (cmd_bi)
	{
		out_code = intel->e_code;
		if (ft_strncmp((intel->cmd_x)[0], "cd", 3))
			free(cmd);
	}
	free_intel(intel);
	exit(out_code);
}
