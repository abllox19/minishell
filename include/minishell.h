/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asoumare <asoumare@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/13 18:54:43 by asoumare          #+#    #+#             */
/*   Updated: 2025/02/26 23:54:56 by asoumare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H
# include "../libft/libft.h"
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <signal.h>
# include <string.h>
# include <stdbool.h>
# include <ctype.h>
# include <sys/wait.h>
# include <fcntl.h>
# include <limits.h>
# include <readline/readline.h>
# include <readline/history.h>
# include <sys/stat.h>

extern int	g_signal;

typedef struct s_csi
{
	char					**cmd;
	int						heredoc;
	char					*hcontent;
	char					*name_heredoc;
	t_list					*contents;
	struct s_csi			*next;
}				t_csi;

typedef struct s_stock
{
	int				simple_cote;
	int				double_cote;
	int				pipex;
	int				e_code;
	int				display;
	int				kill_heredoc;
	char			***cmd;
	char			**path;
	t_list			*env;
	char			**s_env;
	char			**cmd_x;
	int				signaled;
	t_list			*lst_redir;
	int				redir;
	int				last_status_code;
	int				n_cmd;
	int				index;
	pid_t			pid2;
	pid_t			pid_in_between;
	int				fd_in;
	t_csi			*head_intel_lst;
	pid_t			*child_pid;
}				t_stock;

/*      les split       */

char	**ft_split_cmd(char const *s);
int		ft_str_tab_len(char **str);
int		ft_count_lines(char ***cmd);
size_t	ft_count_words(char ***map);
int		ft_cont_line_cmd(char ***cmd);
char	**ft_split_world(char const *s);

/*       bulting          */

void	pwd(t_list *env);
char	*cd(char *src, t_stock *slack);
int		echo(char **str);

/*       exit           */

int		close_shell(t_stock *slack, t_csi **lst);
void	ft_free_cmd(char ***cmd);
void	ft_free_tab(char **tab);

/*		expand			*/

char	***expend(const char *src, t_stock *slack);
char	*sprint(char *result, char c);
char	*expand_variable(const char *str, t_list *env, size_t *x);
char	***ex_build(char **str, char **p, char ***r, t_stock *s);
int		ex_check(const char *src, t_stock *slack);
size_t	ft_cotelen(const char *str);

/*          exec           */

char	**get_path(char **env);
char	*build_and_search(char **path, char *cmd);
char	*set_cmd(t_stock *intel, char *cmd, int *cmd_bi);
void	exec_cmd(char ***cos, t_stock *intel);
int		open_infile(char *f_in, int fd_out);
int		write_outfile(int read_var, char *path_outfile);
void	pipex(t_stock *intel, t_csi *lst);
int		check_fork(int *fd);
void	end_of_process(int *fd, char **path, t_stock *intel, pid_t *pid);
int		next_child(int *fd, t_stock *intel, t_csi *lst);
int		child_in_between(int *fd, t_stock *i, int f, t_csi *l);
void	creat_heredoc(int *fd_in, char *str, char *tmpfile);
void	handle_execve(char *cmd, char ***cos, t_stock *intel, int *out_code);
void	handle_directory_check(char *cmd, int *out_code);
int		init_cmd(char ***cos, t_stock *intel, char **cmd, int *cmd_bi);

/* pipex utils prototypes */
void	redir_and_built_in(t_stock *i, t_csi **l, int *fd, pid_t *p);
void	out_child(t_stock *intel, int *fd, t_csi *lst);
void	clean_and_next(t_stock *intel, t_csi **lst);
void	clean_and_close(t_stock *intel, t_csi *tlst, int *fd);
void	run_and_save(t_stock *intel, t_csi *lst, int *fd);
void	next_handler(t_csi *lst, int *fd, int *flag);

/*      signaux         */

void	ctrl_c(int sig);
void	initialize_shell(t_stock *stock, int uselessarg, char **uselessenv);
int		sig_event(void);
void	handle_signal_status(t_stock *stock);
void	set_signal_parent(void);
void	set_signal_child(void);
void	set_signal_parent_exec(void);
void	export(char **str, t_stock *slack);
t_list	*unset(t_stock *slack, char **str);

/*		plus           */
size_t	ft_motlen_ex(const char *str);
size_t	count_worlds_cmd(char const *s);
ssize_t	print_context(char *str, int fd);
int		ft_isdigit_str(char *c);
void	printenv(char **env, int i);
int		parse(const char *str);
int		check(char *str, t_stock *slack, int *flag);
char	**lst_to_str(t_list *env);
size_t	ft_motlen(const char *str);
size_t	count_cmd(char const *s);
t_list	*load_env(char **env);
char	*write_tab(char const *s, int len);
char	**sort_env(t_list *env);
int		check_display_built_in(char **c, t_stock *i, t_csi **l, int *f);
void	free_cmds_intels_list(t_csi **head);
void	save_redir(t_list *cmds, t_stock *intel);
void	redir_creation(int *fd, int *f, t_list *c, t_stock *i);

// Prototypes pour les sous-fonctions de display_built_in
void	handle_pwd_next(char **cmd, t_stock *intel);
void	handle_export_next(t_stock *intel);
void	handle_env_next(t_stock *intel);
void	handle_echo_next(char **cmd, t_stock *intel);
void	handle_unset_next(char **cmd, t_stock *intel);

void	handle_pwd_check(char **cmd, t_stock *intel);
void	handle_export_check(char **cmd, t_stock *intel);
void	handle_env_check(char **cmd, t_stock *intel);
void	handle_cd_check(char **cmd, t_stock *intel, int nb_worlds);
void	close_area(t_stock *intel, t_csi **lst, int *fd);
void	handle_exit_check(char **c, t_stock *i, t_csi **l, int *f);
void	print_pwd(char **env);
void	close_area(t_stock *intel, t_csi **lst, int *fd);
int		handle_unset_check(char **cmd, t_stock *intel);
int		handle_echo_check(t_stock *intel);
void	free_intel(t_stock *intel);
int		display_built_in(char **cmd, t_stock *intel);
void	free_str_array(char **array);
void	handle_append_redirection(t_list **infor_redir, t_list *cmds);
void	handle_input_output_redirection(t_list **infor_redir, t_list *cmds);
int		process_redirection(t_list *cmds, t_list **infor_redir, t_list **ret);

/* File and redirection handling */
char	*ft_str_add_word(char *str1, char *append);
void	cancel_heredoc(int c);
int		words_counts(char *str);
int		ft_count_elmts(char **lst_str);
void	free_intel(t_stock *intel);
void	new_stdin(t_stock *intel, int *fd_out, int *fd_in, t_list *cmds);
void	new_stdout(t_stock *intel, int *fd_out, int *fd_in, t_list *cmds);
void	update_stdout(t_stock *intel, int *fd_out, int *fd_in, t_list *cmds);
void	redir_creation(int *fd_in, int *fd_out, t_list *cmds, t_stock *intel);

/* Redirection handlers */
void	handle_append_redirection(t_list **infor_redir, t_list *cmds);
void	handle_input_output_redirection(t_list **infor_redir, t_list *cmds);
int		process_redirection(t_list *cmds, t_list **infor_redir, t_list **ret);
void	save_redir(t_list *cmds, t_stock *intel);
void	creat_heredoc(int *fd_in, char *str, char *tmpfile);
void	handle_redir_creation(int *fd_in, int *fd_out, t_stock *intel);
int		handle_heredoc_out(int *fd_in, t_csi *lst, char *tmp_file);
int		handle_dup2_out(int fd_in, int fd_out);
int		fct_stdout(int fd_out, t_csi *lst, t_stock *intel);
int		check_fork(int *fd);
int		init_pipex(t_stock *intel, t_csi *tlst, int *flag);

/*			liste chaine		*/

char	**lst_to_str(t_list *env);

/*		herdoc		*/

int		process_heredoc(char **c, t_csi *t, int *i, t_csi **l);
void	handle_heredoc(char **cmd, t_csi *tmp, int *i);
void	intel_lstadd_back(t_csi **alst, t_csi *new);
int		words_count(char *str);
char	*hdoc(char *eof);
int		check_heredoc(char **cmd, t_csi **lst);

/*		align		*/

int		process_command(char *input, t_stock *stock, t_csi **lst);
void	ft_str_add_list(t_list **lst, char *append);
void	cleanup_and_exit(t_stock *stock);

/*			lonnnngggg			*/

t_csi	*intel_lstnew(void);
t_csi	*align(char ***cmds);
int		istattycheck(void);

#endif