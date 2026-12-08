#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#include "tc.h"

#define STDIN_MAX_BUFF_SIZE 4096
#define PATH_MAX pathconf("/", _PC_PATH_MAX)

void create_process(char *const argv[]);

void parse_command(char in[STDIN_MAX_BUFF_SIZE], char *(*out)[STDIN_MAX_BUFF_SIZE]);

int main(int argc, char *argv[]) {
	

	while(true) {
		tc_set_color_standard(TC_BLUE);
		printf("martino");
		tc_set_color_standard(TC_YELLOW);
		printf("@");
		tc_set_color_standard(TC_RED);
		char cwd[PATH_MAX];
		getcwd(cwd, PATH_MAX);
		printf("%s", cwd);
		tc_set_color_standard(TC_GREEN);
		printf("> ");
		tc_set_color_default();

		char command[STDIN_MAX_BUFF_SIZE];
		char *arguments[STDIN_MAX_BUFF_SIZE];
		if(fgets(command, STDIN_MAX_BUFF_SIZE, stdin) == NULL) {
			if(errno != 0) {
				perror("fgets");
				exit(1);
			} else {
				putchar('\n');
				exit(0);
			}
		}

		parse_command(command, &arguments);

		if(strncmp(arguments[0], "exit", strlen("exit")) == 0) {
			exit(0);
		} else if(strncmp(arguments[0], "cd", strlen("cd")) == 0) {
			if(arguments[1] != NULL) {
				chdir(arguments[1]);
			} else {
				chdir("/home/martino");
			}
		} else {
			create_process(arguments);
		}
	}

	return 1;
}
void create_process(char *const argv[]) {
	pid_t pid = fork();
	if(pid == 0) {
		//child
		if(execvp(argv[0], argv) < 0) {
			perror("execvp");
			exit(1);
		}
	} else {
		//parent
		int status;
		if(waitpid(pid, &status, 0) < 0) {
			fprintf(stderr, "error waiting process %d to stop\n", pid);
			exit(1);
		}
		if(!WIFEXITED(status)) {
			fprintf(stderr, "child exited abnormaly\n");
			exit(1);
		}
	}
}
void parse_command(char in[STDIN_MAX_BUFF_SIZE], char *(*out)[STDIN_MAX_BUFF_SIZE]) {
	size_t n = 0;

	(*out)[n++] = in;
	for(size_t i = 0; in[i] != '\0'; i++) {
		if(in[i] == ' ') {
			in[i] = '\0';
			(*out)[n++] = in + i + 1;
		} else if(in[i] == '\n') {
			in[i] = '\0';
			break;
		}
	}
	(*out)[n] = NULL;
}
