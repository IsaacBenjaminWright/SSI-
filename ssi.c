#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>

typedef struct back_job {
    pid_t pid;
    char *command;
    struct back_job *next;
} back_job;

back_job *back_head = NULL;

pid_t fore_pid = 0; // 0: start with no foreground process


void s_handler(int sig) {
    (void)sig; // supress warning in make
    if (fore_pid != 0) {
        kill(fore_pid, SIGINT); // forward SIGINT to the foreground process
    } else {
        printf("\n");        
        fflush(stdout);
    }
}
//ad job to bglist
void add_back_job(pid_t pid, char *command) {
    back_job *new_job = malloc(sizeof(back_job));
    new_job->pid = pid;
    new_job->command = strdup(command);  // copy cmd to print on termination
    new_job->next = back_head;
    back_head = new_job;
}

// Remove a job from bglist
void remove_back_job(pid_t pid) {
    back_job **current = &back_head;
    while (*current) {
        if ((*current)->pid == pid) {
            back_job *tmp = *current;
            *current = (*current)->next;
            free(tmp->command);
            free(tmp);
            return;
        }
        current = &((*current)->next);
    }
}

void check_back_jobs() {
    back_job *current = back_head;
    while (current) {
        int status;
        pid_t result = waitpid(current->pid, &status, WNOHANG);
        if (result > 0) {
            printf("%d: %s has terminated.\n", current->pid, current->command);
            remove_back_job(current->pid);
            current = back_head; // start from head
        } else {
            current = current->next;
        }
    }
}

// to read a line
char *read_line() {
    char *line = NULL;
    size_t bufsize = 0;
    // ctrl d
    if (getline(&line, &bufsize, stdin) == -1){

        free(line);
        printf("\n");
        exit(EXIT_SUCCESS);
    }
    return line;
}

// parses line into args
char **split_line(char *line) {
     int bufsize = 64;
    int position = 0;
    char **arguments = malloc(bufsize * sizeof(char*));
    char *token;

    if (!arguments) {
        fprintf(stderr, "ssi: allocation error\n");
        exit(EXIT_FAILURE);
    }

    token = strtok(line, " \t\r\n\a"); // split on space tab and \n
    while (token != NULL) {
        arguments[position++] = token;

        if (position >= bufsize) {
            bufsize += 64;
            arguments = realloc(arguments, bufsize * sizeof(char*));
            if (!arguments) {
                fprintf(stderr, "ssi: allocation error\n");
                exit(EXIT_FAILURE);
            }
        }

        token = strtok(NULL, " \t\r\n\a");
    }
    arguments[position] = NULL;
    return arguments;
}

// executes commands
int execute(char **args) {
    if (args[0] == NULL) {
        return 1; // empty
    }

    // exit
    if (strcmp(args[0], "exit") == 0) {
        exit(EXIT_SUCCESS);
    }

    //cd
    if (strcmp(args[0], "cd") == 0) {
        if (args[1] == NULL) {
            fprintf(stderr, "ssi: expected argument to \"cd\"\n");
        } else {
            if (chdir(args[1]) != 0) {
                fprintf(stderr, "ssi: %s: No such file or directory\n", args[0]);
            }
        }
        return 1;
    }

    if (strcmp(args[0], "bglist") == 0) {
    back_job *current = back_head;
    int count = 0;
    while (current) {
        printf("%d: %s\n", current->pid, current->command);
        count++;
        current = current->next;
    }
    printf("Total Background jobs: %d\n", count);
    return 1;
}

    // backgrund execution
   if (strcmp(args[0], "bg") == 0) {
    if (args[1] == NULL) {
        fprintf(stderr, "ssi: expected command after \"bg\"\n");
        return 1;
    }

    // command str for tracking and term.
    char cmd_str[1024] = "";
    for (int i = 1; args[i] != NULL; i++) {
        strcat(cmd_str, args[i]);
        strcat(cmd_str, " ");
    }

    char **back_args = &args[1];

    pid_t pid = fork();
    if (pid == 0) { // Child here
        if (execvp(back_args[0], back_args) == -1) {
            perror("ssi");
        }
        exit(EXIT_FAILURE);
    } else if (pid < 0) {
        perror("ssi");
    } else { // parent here
        add_back_job(pid, cmd_str);
        printf("[Started background process %d]\n", pid);
    }
    return 1;
}

    pid_t pid = fork();
if (pid == 0) { // child here
    signal(SIGINT, SIG_DFL);

    if (execvp(args[0], args) == -1) {
        perror("ssi");
    }
    exit(EXIT_FAILURE);
} else if (pid < 0) { 
    perror("ssi");
} else { // Parent here
    fore_pid = pid;                   
    waitpid(pid, NULL, 0); // wait for child
    fore_pid = 0;
}
    return 1;
}

int main() {
    signal(SIGINT, s_handler);
    char *line;
    char **args;
    int status;
    char cwd[1024];

    do {
    check_back_jobs(); // check for terminateed background jobs

    if (getcwd(cwd, sizeof(cwd)) != NULL) {
        printf("%s > ", cwd);
    } else {
        perror("getcwd");
        printf("> ");
    }

    line = read_line();
    args = split_line(line);
    status = execute(args);

    free(line);
    free(args);
} while (status);

    return EXIT_SUCCESS;
}