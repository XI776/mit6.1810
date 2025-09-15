#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fcntl.h"
#include "user/user.h"


int
main(int argc, char *argv[]) {
    if(argc == 1) {
        char missingFile[] = "sixfive: missing file\n"; 
        write(1, missingFile, strlen(missingFile));
        exit(1);
    }

    for(int i = 1; i < argc; i++) {
        char *filename = argv[i];
        int fd;
        if((fd = open(filename, O_RDONLY)) < 0){
        fprintf(2, "sixfive: cannot open %s\n", filename);
        exit(1);
        }

        char ch;
        char *separators = "-\r\t\n./,";
        char token[512];
        int is_num = 1;
        int index = 0;
        while(read(fd, &ch, 1) == 1) {
            if(strchr(separators, ch)) {
                is_num = 1;
                if(index > 0) {
                    token[index] = '\0';
                    int res = atoi(token);
                    if(res % 5 == 0 || res % 6 == 0) {
                        int start = 0;
                        while(start < index && token[start] == '0') 
                            start++;
                        if(start == index) {
                            write(1, "0", 1);
                        }
                        else {
                            write(1, token + start, index - start);
                        }
                        write(1, "\n", 1);
                    }
                    index = 0;
                }
            } 
            else {
                if(ch >= '0' && ch <='9' && is_num) {
                    token[index++] = ch;
                }
                else {
                    is_num = 0;
                }
            }
        }
        if(index > 0) {
            token[index] = '\0';
            int res = atoi(token);
            if(res % 5 == 0 || res % 6 == 0) {
                int start = 0;
                while(start < index && token[start] == '0') 
                    start++;
                if(start == index) {
                    write(1, "0", 1);
                }
                else write(1, token + start, index - start);
                write(1, "\n", 1);
            
        }
    }
    
    }
    exit(0);
}
