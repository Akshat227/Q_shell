#include <stdio.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <sys/wait.h>
#include <unistd.h>
#include <string.h>

#define TOK_DELIM " \t\r\n"
#define RED "\033[0;31m"
#define RESET "\033[0m"
#define BUFFER_SIZE 1024

char *read_line();
char **split_line(char *);
int dash_exit(char **);
int dash_execute(char **);
int dash_line(char **);

int dash_execute(char **args)
{
    pid_t cpid;
    int status;

    if (strcmp(args[0], "exit") == 0)
    {
        return dash_exit(args);
    }

    cpid = fork();

    if (cpid == 0)
    {
        if (execvp(args[0], args) < 0)
            printf("dash: command not found: %s\n", args[0]);
        exit(EXIT_FAILURE);
    }
    else if (cpid < 0)
        printf(RED "Error forking" RESET "\n");
    else
    {
        waitpid(cpid, &status, WUNTRACED);
    }

    return 1;
}

int dash_exit(char **args)
{
    (void)args;
    return 0;
}

char **split_line(char *line)
{
    int buffsize = 1024, position = 0;
    char **tokens = malloc(buffsize * sizeof(char *));
    char *token;

    if (!tokens)
    {
        fprintf(stderr, "%sdash: Allocation error%s\n", RED, RESET);
        exit(EXIT_FAILURE);
    }
    token = strtok(line, TOK_DELIM);
    while (token != NULL)
    {
        tokens[position] = token;
        position++;

        if (position >= buffsize)
        {
            buffsize += BUFFER_SIZE;
            tokens = realloc(tokens, buffsize * sizeof(char *));

            if (!tokens)
            {
                fprintf(stderr, "%sdash: Allocation error%s\n", RED, RESET);
                exit(EXIT_FAILURE);
            }
        }

        token = strtok(NULL, TOK_DELIM);
    }

    tokens[position] = NULL;

    return tokens;
}

char *read_line()
{
    int buffersize = BUFFER_SIZE;
    int position = 0;
    char *buffer = malloc(sizeof(char) * buffersize);
    int c;

    if (!buffer)
    {
        fprintf(stderr, "%sdash: Allocation error%s\n", RED, RESET);
        exit(EXIT_FAILURE);
    }

    while (true)
    {
        c = getchar();
        if (c == EOF || c == '\n')
        {
            buffer[position] = '\0';
            return buffer;
        }
        else
        {
            buffer[position] = c;
        }
        position++;

        if (position >= buffersize)
        {
            buffersize += BUFFER_SIZE;
            buffer = realloc(buffer, buffersize);
            if (!buffer)
            {
                fprintf(stderr, "%sdash: Allocation error%s\n", RED, RESET);
                exit(EXIT_FAILURE);
            }
        }
    }
}

void print_banner()
{
    printf("\n");
    printf("  ██████╗     ███████╗██╗  ██╗███████╗██╗     ██╗\n");
    printf("  ██╔═══██╗    ██╔════╝██║  ██║██╔════╝██║     ██║\n");
    printf("  ██║   ██║    ███████╗███████║█████╗  ██║     ██║\n");
    printf("  ██║▄▄ ██║    ╚════██║██╔══██║██╔══╝  ██║     ██║\n");
    printf("  ╚██████╔╝    ███████║██║  ██║███████╗███████╗███████╗\n");
    printf("   ╚══▀▀═╝     ╚══════╝╚═╝  ╚═╝╚══════╝╚══════╝╚══════╝\n");
    printf("\n");
    printf("  Welcome to Q_SHELL - A Simple Command Shell\n");
    printf("  Type 'exit' to quit\n");
    printf("\n");
}

int dash_line(char **args)
{
    if (args[0] == NULL)
        return 1;
    return dash_execute(args);
}

void loop()
{
    char *line;
    char **args;
    int status = 1;

    do
    {
        printf("Q_shell/User-->");
        line = read_line();
        args = split_line(line);
        status = dash_line(args);
        free(line);
        free(args);
    } while (status);
}

int main()
{
    print_banner();
    loop();
    return 0;
}