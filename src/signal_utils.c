/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signal_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asoumare <asoumare@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/25 23:17:33 by asoumare          #+#    #+#             */
/*   Updated: 2025/02/25 23:22:05 by asoumare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	handle_signal_status(t_stock *stock)
{
	if (stock->signaled == 128 + SIGINT)
		ft_putstr_fd("\n", 2);
	else if (stock->signaled == 128 + SIGQUIT)
		write(STDERR_FILENO, "Quit (core dumped)\n", 20);
}

void	initialize_shell(t_stock *stock, int uselessarg, char **uselessenv)
{
	(void)uselessarg;
	(void)uselessenv;
	set_signal_parent();
	stock->signaled = 0;
	g_signal = 0;
}
