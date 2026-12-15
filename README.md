# minishell

Un shell Unix minimal écrit en C, inspiré de bash (projet 42, en binôme).

## Fonctionnalités
- Lecture de la ligne avec `readline`, historique des commandes
- Lexer → parser → expander → executor
- Pipes (`|`) et redirections (`<`, `>`, `>>`, heredoc `<<`)
- Expansion des variables d'environnement et de `$?`, gestion des quotes simples et doubles
- Builtins : `echo -n`, `cd`, `pwd`, `export`, `unset`, `env`, `exit`
- Signaux : `Ctrl-C`, `Ctrl-D`, `Ctrl-\` comme dans bash
- Détection des erreurs de syntaxe avant l'exécution

## Organisation du code
```
src/lexer/          découpe la ligne en tokens
src/parsing/        construit les commandes
src/expander/       remplace les variables
src/executor/       fork, pipes, redirections, heredoc, attente des processus
src/builtins/       commandes internes
src/signals/        gestion des signaux
```

## Utilisation
```bash
make
./minishell
```
