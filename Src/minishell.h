/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/14 12:22:59 by mlaurent          #+#    #+#             */
/*   Updated: 2026/12/03 13:24:03 by mlaurent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include "libft.h"
# include <ctype.h>
# include <errno.h>
# include <stdio.h>
# include <readline/history.h>
# include <readline/readline.h>
# include <signal.h>
# include <sys/stat.h>
# include <sys/types.h>
# include <sys/wait.h>

extern volatile sig_atomic_t	g_signal_received;

typedef struct s_env			t_env;
typedef struct s_command		t_command;

typedef struct s_env_var
{
	char						*key;
	char						*value;
	struct s_env_var			*next;
}								t_env_var;

typedef struct s_finder
{
	char						**dirs;
	struct stat					st;
	char						*path;
	char						*try;
}								t_finder;

typedef struct s_heredoc_data
{
	char						*line;
	char						*delimiter;
	int							fd;
	t_env						*env;
	bool						expand_vars;
}								t_heredoc_data;

typedef struct s_piper
{
	char						**tokens;
	char						*tok;
	int							count;
}								t_piper;

typedef struct s_executor
{
	int							pipe_fd[2];
	pid_t						pid;
	pid_t						*child_pids;
	int							child_count;
}								t_executor;

typedef struct s_expander
{
	int							size;
	int							i;
	int							j;
	int							start;
	int							end;
	int							exit_status;
	char						*expanded;
	char						*tmp;
	bool						s_quotes;
	bool						d_quotes;
}								t_expander;

typedef struct s_unquoter
{
	char						*unquoted;
	int							i;
	int							j;
	bool						s_quotes;
	bool						d_quotes;
}								t_unquoter;

typedef struct s_command
{
	char						**argv;
	int							fds_input;
	int							fds_output;
	int							invalid_cmd;
}								t_command;

// Structure for redirection data to reduce argument count
typedef struct s_redirect_data
{
	t_env						*env;
	int							*j;
}								t_redirect_data;

typedef struct s_env
{
	char						*line;
	char						**tokens;
	char						**envp;
	int							nb_cmds;
	int							exit_status;
	int							exit_code;
	int							prev_pipe_fd[2];
	t_command					*cmds;
	t_env_var					*env_list;
}								t_env;

// signal.c
void							handle_sigint(int sig);
void							handle_sigint_child(int sig);
void							handle_pending_signals(t_env *env);
void							setup_signals(void);
void							setup_signals_child(void);

// signal2.c
void							reset_signals(void);
void							handle_sigint_heredoc(int sig);
void							restore_parent_signals(void);

// process_line.c
void							update_envp_and_execute(t_env *env);
int								split_and_parse_commands(t_env *env);
int								prepare_commands(t_env *env);
int								read_and_validate_input(t_env *env);
void							process_line(t_env *env);

// validate_pipes.c
bool							ends_with_pipe(const char *line);
bool							has_consecutive_pipes(const char *line);
bool							is_starting_with_pipe(const char *line);
bool							is_invalid_pipe_syntax(t_env *env);

//  find_path.c
void							init_finder(t_finder *finder, t_env *env);
char							*handle_direct_path(char *cmd, struct stat *st);
char							*find_command_path(t_env *env, int j);
char							*search_in_path(t_env *env, char *cmd);
char							*print_and_return_null(char *cmd, char *msg,
									int err);
char							*try_path(t_finder *finder, char *cmd);

// close_fds.c
void							close_fds(t_env *env, int i, int pipe_fd[2]);
void							close_command_fds(t_command *cmd);
void							update_or_close_pipe(t_env *env, int i,
									int pipe_fd[2]);
void							close_previous_pipe(t_env *env);

//  execve.c
void							handle_execve_or_fail(t_env *env, char *path,
									char **argv);
int								handle_path_errors(char *cmd);
int								handle_builtin(t_env *env, t_executor *executor,
									char **argv);
int								should_exit_early(char **argv);
void							make_execve(t_env *env, t_executor *executor,
									int i);

// handle_execution.c
int								make_fork(t_env *env, t_executor *executor,
									int i);
int								handle_single_builtin(t_env *env,
									t_executor *executor, int i);
int								handle_invalid_or_builtin(t_env *env,
									t_executor *executor, int i);
void							invalid_commands(t_env *env,
									t_executor *executor, int i);
int								init_and_check_pipe(t_env *env,
									t_executor *executor, int i);

// exec_utils.c
void							init_executor(t_executor *executor, t_env *env);
void							wait_for_children(pid_t *pids, int count,
									t_env *env);
void							cleanup_executor(t_executor *executor);

//  execution.c
void							handle_input_redirection(t_env *env, int i);
void							handle_output_redirection(t_env *env, int i,
									int pipe_fd[2]);
void							prepare_fds(t_env *env, int i, int pipe_fd[2]);
void							prepare_fds_for_builtin(t_env *env, int i);
void							execute_commands(t_env *env);

// environment_variables1.c
bool							expandable_variable(char *cmd);
void							init_expander(t_env *env, t_expander *expander);
void							count_s_quotes(t_expander *expander);
void							count_d_quotes(t_expander *expander);
void							handle_question_mark(t_expander *expander);

// environment_variables2.c
int								extract_variable_name(const char *cmd,
									t_expander *expander);
void							update_size_from_env(t_env *env,
									t_expander *expander);
int								count_variable(t_env *env, const char *cmd,
									t_expander *expander);
int								calculate_expansion(t_env *env, const char *cmd,
									t_expander *expander);
void							expand_s_quotes(t_expander *expander);

// environment_variables3.c
void							expand_d_quotes(t_expander *expander);
void							extract_var_name(const char *cmd,
									t_expander *expander);
void							join_exit_status(t_expander *expander);
void							join_string(t_env *env, const char *cmd,
									t_expander *expander);
void							join_variables(t_env *env, const char *cmd,
									t_expander *expander);
void							make_expansion(t_env *env, const char *cmd,
									t_expander *expander);
// environment_variables4.c
int								has_env_var(char *cmd);
char							*expand_variable(t_env *env, char *cmd);
void							process_cmd_position(t_env *env, char ***all,
									int i);
void							environ_variable(t_env *env, char ***all);

// environment_variables5.c
void							expand_d_quotes(t_expander *expander);
void							extract_var_name(const char *cmd,
									t_expander *expander);
void							join_exit_status(t_expander *expander);

// quotes_removal.c
void							init_unquoter(t_unquoter *unquoter, char *cmd);
char							*remove_quotes(char *cmd);
void							remove_useless_quotes(char ***all, int i);

// tokens_else.c
size_t							count_cmds_tokens(const char *s);
char							*next_token(const char *s, size_t *i);
int								is_token_delim(char c);

// split_else.c
char							**ft_split_else(const char *src);
char							*next_meta(const char *s, size_t *i);
size_t							scan_quoted(const char *s, size_t pos);
char							*substr_dup(const char *s, size_t len);

// tokens.c
int								ft_count_tokens(const char *s);
char							*ft_copy_token(const char *start, int len);
void							ft_free_tokens(char **tokens, int n);
const char						*ft_next_token(const char *s, char **tok);

// meta.c
int								is_meta_start(char c);
int								meta_len(const char *s);
// split_pipes.c
char							ft_update_quote(char quote, char c);
void							skip_spaces(const char *s, size_t *i);
void							init_piper(t_piper *piper, const char *s);
char							**ft_split_pipe(const char *s);

// exit.c
void							error_exit(t_env *env, char *str);
void							exit_clear_minishell(t_env *env);
void							exit_minishell(t_env *env);

// cleanup.c
void							ft_free_split_1(char **split);
void							free_cmds(t_command *cmd);
void							prepare_next_line(t_env *env);
void							error_next_line(t_env *env, char *str);

// heredoc.c
char							*expand_heredoc_variables(char *line,
									t_env *env);
bool							is_delimiter_quoted(char *str);
char							*clean_delimiter(char *delimiter);
void							create_heredoc(char *delimiter, int fd,
									t_env *env, bool expand_vars);
int								execute_heredoc_child(char *delimiter,
									bool expand_vars, t_env *env);
int								handle_heredoc(t_command *cmd, char **all,
									int i, t_env *env);
// redirections.c
int								input_redirection(t_command *cmd, char *file);
int								output_redirection(t_command *cmd, char *file,
									bool append);
int								handle_single_redirect(t_command *cmd,
									char **all, int *i, const char *type);
int								handle_redirection(t_command *cmd, char **all,
									int *i, t_redirect_data *data);
int								handle_heredoc_redirect(t_command *cmd,
									char **all, int *i, t_env *env);

// make_commands.c
void							init_cmds(t_command *cmd);
void							malloc_cmd(t_command *cmd, char **all);
bool							is_metachar(const char *str);
void							cleanup_empty_argv(t_command *cmd);
int								process_heredocs_first(t_command *cmd,
									char **all, t_env *env);

int								append_arg(t_command *cmd, char *arg, int *j);
int								parse_token(t_command *cmd, char **all,
									t_env *env);
int								process_single_cmd(t_env *env, int i);
int								make_cmds(t_env *env);

// environment1.c
void							free_env_list(t_env_var *env);
t_env_var						*new_env_var(const char *key,
									const char *value);
void							add_env_var(t_env_var **env_list,
									t_env_var *new_node);
int								add_env_entry(t_env_var **env_list,
									char *entry);
void							init_env_list(t_env *env, t_env_var **env_list,
									char **envp);
// environment2.c
char							*ft_getenv(t_env_var *env_list,
									const char *key);
char							*make_env_entry(t_env_var *var);
int								env_list_size(t_env_var *env_list);
void							free_envp_array(char **envp, int count);
char							**ft_copy_envp(t_env_var *env_list);

// builtins.c
int								is_builtin(char *cmd);
int								exec_builtin(t_env *env, t_executor *executor,
									char **args);
void							init_exit(t_env *env, t_executor *executor,
									char **args);
// builtin_cd.c
int								builtin_cd(t_env *env, char **args);

// builtin_echo.c
int								builtin_echo(char **args);

// builtin_exit.c
int								is_numeric(const char *str);
void							ft_exit(t_env *env, char **args);
void							ft_exit2(char **args);

// builtin_export.c
int								builtin_export(char **args,
									t_env_var **env_list);
int								handle_export_argument(char *arg,
									t_env_var **env_list);
void							print_export_env(t_env_var *env_list);
void							update_or_add_env(t_env_var **env,
									const char *key, const char *value);
int								is_valid_identifier(const char *str);

// builtin_unset.c
void							builtin_unset(char **args,
									t_env_var **env_list);

// builtin_pwd.c
int								builtin_pwd(void);

// builtin_env.c
void							builtin_env(t_env_var *env_list);

void							init_env(t_env *env, char *envp[]);

#endif
