#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
char error[] = "sleep: missing operand\n";
// char negative[] = "sleep: invalid option -- ";
char standard[] = "(nothing happens for a little while)\n";
int
main(int argc, char *argv[])
{
    
    if(argc == 1) {
        // write(2, error, strlen(error));
        exit(1);
    }
    for(int i = 1; i < argc; i++) {
        int ticks = atoi(argv[i]);
        pause(ticks * 10);
    }
    write(1, standard, strlen(standard));
    exit(0);

}
