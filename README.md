# 🐚 Minishell – 42

**Minishell** is a project from the 42 school whose goal is to recreate a **minimal Unix shell** in C, inspired by **bash**.  
This project provides a deep understanding of how a shell works internally: processes, signals, pipes, redirections, and environment variables.

---

## 🎯 Objectives

- Understand process creation and management
- Handle **pipes**, **redirections**, and **signals**
- Implement required **built-in commands**
- Manage environment variables
- Reproduce basic `bash` behavior (without bonuses)

---

## ⚙️ Implemented Features

### 🔹 Prompt
- Interactive prompt display
- Command line input
- Command history (via `readline`)

---

### 🔹 Command Execution
- Execution of commands using `PATH`
- Argument handling
- Proper exit status management (`$?`)

---

### 🔹 Builtins (mandatory)
- `echo` (with `-n` option)
- `cd` (relative and absolute paths)
- `pwd`
- `export`
- `unset`
- `env`
- `exit`

---

### 🔹 Redirections
- `<` input redirection
- `>` output redirection
- `>>` output redirection (append mode)
- `<<` **here-document**

---

### 🔹 Pipes
- Pipe handling (`|`)
- Execution of multiple chained commands

---

### 🔹 Environment Variables
- Variable expansion (`$VAR`)
- `$?` handling
- Environment duplication and modification

---

### 🔹 Signal Handling
- `Ctrl-C`: displays a new prompt
- `Ctrl-D`: exits the shell
- `Ctrl-\`: ignored

---

## 🛠️ Compilation

```bash
make
```

## Usage

Run the shell : ./minishell

## Author

mleineku – 42 School Student

## License

This project is open-source and reusable for personal or educational purposes.
