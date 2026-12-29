#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>

#define _GNU_SOURCE
#define BUFFSIZE 512

int main(void)
{
    pid_t pid;
    uintptr_t baseAdress;
    char buff[BUFFSIZE];
    char baseAddrBuff[BUFFSIZE];
    char command[BUFFSIZE];
    FILE *pipe = popen("pidof -s assaultcube_client.real", "r");

    fgets(buff, BUFFSIZE, pipe);
    pid = strtoul(buff, NULL, 10);

    if (pid == 0)
    {
        printf("Assault Cube not running!\n");
        pclose(pipe);
        return 1;
    }
    else
    {
        printf("Assault Cube is running! \nPID: %d", pid);
        pclose(pipe);
    }

    int written = snprintf(command, sizeof(command),
                           "grep '/usr/libexec/assaultcube_client.real' /proc/%jd/maps | head -n 1 | cut -d'-' -f1",
                           (intmax_t)pid);

    if (written >= 0 && (size_t)written < sizeof(command))
    {
        pipe = popen(command, "r");
        fgets(baseAddrBuff, BUFFSIZE, pipe);
        baseAdress = strtoul(baseAddrBuff, NULL, 16);
        pclose(pipe);
        printf("\nBase Address: 0x%" PRIxPTR "\n", baseAdress);
    }



    return 0;
}
