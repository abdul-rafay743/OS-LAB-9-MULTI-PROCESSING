#define _GNU_SOURCE
#include <sched.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/sysinfo.h>
#include <sys/wait.h>

int main(int argc, char *argv[]) {
    int n = argc - 1;
    int nums[n];
    for (int i = 0; i < n; i++)
        nums[i] = atoi(argv[i + 1]);

    cpu_set_t mask;
    int nproc = get_nprocs_conf();

    pid_t pid1 = fork();
    if (pid1 == 0) {
        CPU_ZERO(&mask);
        CPU_SET(0 % nproc, &mask);
        sched_setaffinity(0, sizeof(cpu_set_t), &mask);

        int sum = 0;
        for (int i = 0; i < n; i++) sum += nums[i];
        printf("The average value is %d\n", sum / n);
        exit(0);
    }

    pid_t pid2 = fork();
    if (pid2 == 0) {
        CPU_ZERO(&mask);
        CPU_SET(1 % nproc, &mask);
        sched_setaffinity(0, sizeof(cpu_set_t), &mask);

        int mn = nums[0], mx = nums[0];
        for (int i = 1; i < n; i++) {
            if (nums[i] < mn) mn = nums[i];
            if (nums[i] > mx) mx = nums[i];
        }
        printf("The minimum and maximum values are %d and %d.\n", mn, mx);
        exit(0);
    }

    pid_t pid3 = fork();
    if (pid3 == 0) {
        CPU_ZERO(&mask);
        CPU_SET(2 % nproc, &mask);
        sched_setaffinity(0, sizeof(cpu_set_t), &mask);

        for (int i = 0; i < n - 1; i++)
            for (int j = 0; j < n - i - 1; j++)
                if (nums[j] > nums[j + 1]) {
                    int tmp = nums[j];
                    nums[j] = nums[j + 1];
                    nums[j + 1] = tmp;
                }

        printf("Sorted list:");
        for (int i = 0; i < n; i++) printf(" %d", nums[i]);
        printf("\n");
        exit(0);
    }

    waitpid(pid1, NULL, 0);
    waitpid(pid2, NULL, 0);
    waitpid(pid3, NULL, 0);

    return 0;
}
