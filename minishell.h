/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: naastrak <naastrak@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/11 19:17:12 by xzhen             #+#    #+#             */
/*   Updated: 2025/10/15 13:21:19 by naastrak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include <stdlib.h>
# include <stdio.h>
# include <unistd.h>
# include <fcntl.h>
# include <readline/readline.h> 
# include <stdbool.h>
# include <readline/history.h>
# include <sys/stat.h>
# include <sys/types.h> 
# include <sys/wait.h>
# include <string.h>
# include <limits.h>
# include <signal.h>
# include <sys/ioctl.h>
# include <ctype.h>

# define PIPE 1
# define LESS 2
# define MORE 3
# define LESS_LESS 4
# define MORE_MORE 5
# define WORD 6

# define GREEN "\033[0;32m"
# define RESET "\033[0m"

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 1024
# endif

# define EMPTY 0
# define WRITE 1
# define HEREDOC 2
# define CHILD 3 

extern int				g_sig[2];
typedef struct s_data	t_data;
typedef struct s_cmd	t_cmd;
typedef void			(*t_b_in)(t_data *data, t_cmd *cmd);

typedef struct s_token
{
	int				index;
	int				id;
	char			*str;
	struct s_token	*next;
	struct s_token	*prev;
}	t_token;

typedef struct s_redir
{
	int				index;
	int				id;
	char			*str;
	char			*path;
	struct s_data	*data;
	struct s_cmd	*cmd;
	struct s_redir	*next;
	struct s_redir	*prev;
}	t_redir;

typedef struct s_var
{
	int				id;
	char			*name;
	char			*value;
	struct s_var	*next;
	struct s_var	*prev;
}	t_var;

typedef struct s_cmd
{
	char			**args;
	t_b_in			built_in;
	int				pipe_in;
	int				pipe_out;
	char			*heredoc;
	struct s_redir	*redirection;
	struct s_cmd	*next;
	struct s_cmd	*prev;
	struct s_data	*data_p;
}	t_cmd;

typedef struct s_data
{
	struct s_token	*token;
	struct s_var	*var;
	struct s_cmd	*cmd;
	struct s_redir	*redir;
	char			*built_in[8];
	void			(*built_in_functions[8])(struct s_data *data, t_cmd *cmd);
	int				**pipes;
	int				*child_pids;
	int				option;
	int				size;
	int				exit_code;
	char			*pwd;
	char			*old_pwd;
	int				start;
	int				in_single;
	int				in_double;
}	t_data;

int				find_end_word(char *str, int i);
void			builtins_init(t_data *data);
int				miniloop(t_data *data);
void			free_data(t_data *data, int exit_code);
void			loop_routine(t_data *data, char *line);

int				ft_strncmp(const char *s1, const char *s2, size_t n);
char			*ft_strjoin(char *s1, char const *s2);
int				ft_var_lstsize(t_var *var);
void			free_var_list(t_data *data);
char			*ft_strjoin2(char const *s1, char const *s2);

void			free_redir_list(t_redir *redir);
void			free_cmd_list(t_data *data);
char			*ft_substr(char const *s, unsigned int start, size_t len);
char			*ft_strdup(const char *s);
size_t			ft_strlen(const char *str);

int				ft_strcmp(char *s1, char *s2);
void			*ft_calloc(size_t nmemb, size_t size);
char			*ft_strchr(const char *s, int c);
void			ft_putstr_fd(char *str, int fd);
void			*ft_memset(void *s, int c, size_t n);

int				ft_nbrlen(long n);
char			*ft_itoa(int n);
int				ft_cmd_lstsize(t_cmd *cmd);
char			*ft_strcat(char *s1, char *s2);
int				tab_size(char **tab);

char			*ft_strcpy(char *dest, char *src);
void			read_pipe_in(t_cmd *cmd);
char			*ft_strjoin3(char *s1, char *s2);
int				is_alpha(char c);
int				ft_strstr(char *str, char *to_find);

int				is_pipe(char c);
int				is_whitespace(char c);
int				is_separator(char c);
int				is_word(char *str, int i, int in_quotes);
int				is_redirection(char *str, int i);

int				find_end_word(char *str, int i);
int				find_end_separator(char *str, int i);
int				find_token_id(char *str);
int				check_quotes(char *str);
void			add_token(char *str, t_data *data, int token_id);

int				is_single_quote(char c);
int				is_double_quote(char c);
int				is_quote(char c);
int				is_strnum(const char *str);

void			free_mem(char **tofree);
int				ft_countwords(char const *str, char c);
char			*ft_strduplicate(char const *str, char c);
int				todup(char **dest, char const *s, char c);
char			**ft_split(char const *s, char c);

int				ft_env_to_lst(t_data *data, char **env);
char			*get_name(char *str);
char			*get_value(char *str);
struct s_var	*init_env_var(char *name, char *value, int i);
void			add_var_list(t_data *data, struct s_var *var);

char			**var_list_to_tab(t_var *var);
void			set_exit_code(t_data *data, int exit_code);
void			get_pwd(t_data *data);
void			set_pwd(t_data *data, char *pwd, char *oldpwd);
void			set_pwd2(t_data *data, char *pwd, char *oldpwd);

int				is_cmd(char *str, t_data *data);
int				test_path(char *str, char **bins);
int				test_absolute_path(char *str);
char			**get_binarys(t_data *data);
char			*get_path(t_var *var);

char			*ft_strjoin_char(char *str, char c);
char			*ft_substr_quotes(char *str, int i, t_data *data);

void			env_function(t_data *data, t_cmd *cmd);
void			pwd_function(t_data *data, t_cmd *cmd);
void			append_value(t_data *data, char **args, int *i);
void			export_function(t_data *data, t_cmd *cmd);
void			cd_function(t_data *data, t_cmd *cmd);

int				cd_helper(t_data *data, t_cmd *cmd);
int				cd_home(t_data *data);
int				cd_minus(t_data *data);
char			*get_oldpwd(t_var *var);
char			*get_home(t_var *var);

void			echo_function(t_data *data, t_cmd *cmd);
int				is_n_option(char *str);

void			unset_function(t_data *data, t_cmd *cmd);
void			unset_var(t_data *data, char *str);

char			*get_value_export(char *str);
void			export_var_with_value(char **args, t_data *data, int *i);
void			export_without_value(char **args, t_data *data, int *i);
int				is_env_var(char *str, t_var *var);
void			ft_print_export(t_data *data, t_cmd *cmd);
void			export_error(t_data *data, char *value);
void			update_var(t_var *var, char *new_value);

void			exit_function(t_data *data, t_cmd *cmd);
long long int	ft_atolli(const char *str);
void			ft_free_and_exit(t_data *data, int exit_code);

int				lexer(char *line, struct s_data *data);
void			lexer_redir(char **line, int *start, int *end, t_data *data);
int				find_end_quote(char *str, int i);
void			lexer_word(char **line, int *start, int *end, t_data *data);
void			lexer_quotes(char **line, int *start, int *end, t_data *data);
void			lexer_var(char **line, int *start, int *end, t_data *data);

void			parser(t_data *data);
void			parser_helper(t_token **current, t_cmd **cmd, int *index);
void			add_redirection(t_cmd *cmd, t_token *token);
void			append_cmd(t_cmd **cmd_list, t_cmd *new_cmd);
void			*assign_builtin_pointer(t_data *data, char *str);

void			init_cmd(t_cmd **cmd, t_token *token, t_data *data);
void			clean_token_list(t_data *data);
int				get_cmd_size(void *lst);
void			add_argument(char **args, char *str, int *index);
void			free_token(t_token *token);

void			expander(t_data *data);
void			toggle_quote_status(int *in_quotes, char *quote_char, char c);
void			delete_quotes(t_data *data);
char			*remove_outer_quotes(char *tmp);

char			*change_var(t_data *data, char *var_name);
void			check_for_var2(t_data *data, char **dest, int *i, char *str);
void			check_for_var(t_data *data, char *str, t_cmd *current, int j);
void			expand_var_quotes(t_data *data);
void			toggle_quotes(t_data *data, char c);

int				find_end_var(char *str, int i);
char			*find_command_path(char *str, char **bins);
char			*expand_cmd(char *str, t_data *data);
int				is_only_dollars(char *str);

bool			allocate_pids(t_data *data);
void			handle_exitcode(t_data *data, int status);
void			ft_redirect(t_cmd *cmd, int input, int output);
bool			ft_waitpid(t_data *data);
bool			ft_close_all_fds(t_data *data);
void			ft_unlink_heredocs(t_data *data);

int				is_simple_command(t_cmd *cmd);
int				executor(t_data *data);
bool			ft_execute_cmd(t_cmd *cmd, int index);
void			child(t_cmd *cmd, t_data *data);
bool			ft_execute_pipeline(t_data *data);
void			copy_pipes(t_data *shell);
void			ft_close_fds_child(t_data *data);
void			execute_builtin(t_data *data, t_cmd *cmd);
void			ft_execve_error(char *str, char **tab, t_data *data);

bool			ft_create_pipes(t_data *data);
void			assign_pipes(t_cmd *cmd, int **pipes, int index, int total);
void			ft_assign_pipes(t_data *data);
void			free_pipex(t_data *data);

bool			ft_open_redir(t_data *data);
bool			ft_open_redir2(t_redir *redirection);
void			ft_open_redir_output(t_redir *redir);
void			ft_open_redir_append(t_redir *redir);
bool			ft_open_redir_input(t_redir *redir);
void			ft_open_redir_heredoc(t_redir *redir);
int				ft_heredoc_handler(t_data *data);
int				ft_heredoc_search(t_cmd *cmd);
int				ft_handle_heredoc_helper(t_redir *redir, int fd, char *line);
int				ft_try_open_input(t_redir *redir);

char			*get_next_line(int fd);
char			*ft_strjoin_gnl(char const *s1, char const *s2);
char			*ft_strdup_gnl(char const *s);
char			*ft_strchr_gnl(char const *s, int c);
char			*ft_sub(char **rest, char **line);
char			*ft_sub_2(char **rest, char **line, char **buf);

int				syntax_check(t_data *data);
int				check_redir_syntax2(t_data *data);
void			check_pipes_syntax(t_data *data, t_token *token);
void			check_redir_syntax(t_data *data, t_token *token);
void			check_empty_commands(t_data *data);

void			heredoc_signal(int status);
void			c_signal(int status);
void			signal_handler(int signum);
void			ft_signal(t_data *data, int option);
void			ft_signal_option(t_data *data);
void			sigquit_handler(int signum);
void			globals_init(void);
void			global_c(t_data *data);

void			export_error(t_data *data, char *value);
void			ft_dup2_error(t_data *data);
void			ft_error_heredoc(char *line, int fd, char *str);
void			ft_execve_dir_error(char *str, t_data *data);
void			free_token_list(t_token *token);

#endif