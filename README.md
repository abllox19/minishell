# minishell - un shell en C

Reproduction d'un shell POSIX, projet du tronc commun de l'école 42 : lecture de la ligne de commande avec readline, parsing, expansion, redirections, pipes et builtins.

## Ce qu'il gère

- **Ligne de commande** : readline, avec historique
- **Builtins** : echo (avec -n), cd, pwd, export, unset, env, exit
- **Variables** : $VAR et $? (code de retour de la dernière commande)
- **Quotes** : simples, doubles, et échappement
- **Redirections** : <, >, >> et heredoc (<<)
- **Pipes** : cmd | cmd | cmd
- **Exécution** : commandes externes cherchées dans le PATH, message clair et code 127 si la commande n'existe pas
- **Signaux** : Ctrl-C, Ctrl-D et Ctrl-\ traités dans src/signal.c

## Compilation

    make
    ./minishell

readline doit être installé (paquet libreadline-dev sous Debian et Ubuntu).

## Structure

- src/ : parsing et expansion, exécution, builtins, redirections, pipes, signaux
- include/minishell.h : structures et prototypes
- libft/ : la bibliothèque maison, utilisée pour les chaînes, les listes, ft_printf et get_next_line
