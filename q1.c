#define _GNU_SOURCE
#include <sched.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/sysinfo.h>
#include <sys/wait.h>

int main(void) {
    int nproc = get_nprocs();

    printf("Available CPUs: %d\n", nproc);
    for (int i = 0; i < nproc; i++)
        printf("CPU #%d\n", i);

    int chosen;
    printf("Select CPU: ");
    scanf("%d", &chosen);
    getchar();

    cpu_set_t mask;
    CPU_ZERO(&mask);
    CPU_SET(chosen, &mask);

    printf("Commands will run on CPU #%d. Type 'exit' to quit.\n", chosen);

    char line[1024];
    while (1) {
        printf("shell$ ");
        fflush(stdout);
        fgets(line, sizeof(line), stdin);
        line[strcspn(line, "\n")] = '\0';

        if (strcmp(line, "exit") == 0)
            break;

        pid_t pid = fork();
        if (pid == 0) {
            sched_setaffinity(0, sizeof(cpu_set_t), &mask);
            printf("Running on processor# %d\n", sched_getcpu());
            execl("/bin/sh", "sh", "-c", line, (char *)NULL);
            exit(EXIT_FAILURE);
        }
        waitpid(pid, NULL, 0);
    }

    return 0;
}
