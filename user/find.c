#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fs.h"
#include "kernel/fcntl.h"
#include "kernel/param.h" // 包含 MAXARG
char*
getFileName(char *path)
{

  char *p = path + strlen(path);
  while(p >= path && *p != '/')
    p--;
  p++; // p 指向最后的文件名
  // printf("getFileName is %s\n", p);
  return p;

}
void
run_exec(char* path, char** exec_args) {
  char* nargv[MAXARG];
  int i = 0;
  
  // 复制命令及其参数到新数组
  while(exec_args[i] && i < MAXARG - 2){
    nargv[i] = exec_args[i];
    i++;
  }
  nargv[i] = path;
  nargv[i+1] = 0; // 新的参数列表必须以 0 结尾
  if(fork() == 0) {
    exec(nargv[0], nargv);
  fprintf(2, "find: exec %s failed\n", nargv[0]);
  exit(1);
  }
  else {
    wait(0);
  }
}

void 
find(char* filename, char* path, char** exec_args) 
{
    // printf("filename is %s, path is %s\n", filename, path);
    char buf[512], *p;
    int fd;
    struct dirent de;
    struct stat st;

    if((fd = open(path, O_RDONLY)) < 0){
        fprintf(2, "ls: cannot open %s\n", path);
        return;
    }

    if(fstat(fd, &st) < 0){
        fprintf(2, "ls: cannot stat %s\n", path);
        close(fd);
        return;
    }

    switch(st.type){
    case T_DEVICE:
    case T_FILE:
        if(!strcmp(filename, getFileName(path))) {
            if(exec_args) {
              run_exec(path, exec_args);
            }
            else {
              printf("%s\n", path);
            }
        }
        break;

    case T_DIR:
        // if(strlen(path) + 1 + DIRSIZ + 1 > sizeof buf){
        //     printf("find: path too long\n");
        //     break;
        // }
        strcpy(buf, path);
        p = buf+strlen(buf);
        *p++ = '/';
        while(read(fd, &de, sizeof(de)) == sizeof(de)){
        // 如果是空项，直接下一个
        if(de.inum == 0)
            continue;
          if(strcmp(de.name, ".") == 0 || strcmp(de.name, "..") == 0)
              continue;
        memmove(p, de.name, DIRSIZ);
        p[DIRSIZ] = 0;
        if(stat(buf, &st) < 0){
            printf("find: cannot stat %s\n", buf);
            continue;
        } 
        // printf("DEBUG: filename=%s, path=%s\n", filename, buf);
        find(filename, buf, exec_args);
        // printf("%s\n", fmtname(buf));
        }
        break;
    }
    close(fd);
}
int
main(int argc, char *argv[])
{
  if(argc < 3){
    fprintf(2, "usage: find filename [path]\n");
    exit(1);
  }
  else {
    char* path = argv[1];
    char* filename = argv[2];
    char** exec_args = 0;
    for(int i = 3; i < argc; i++) {
      if(!strcmp(argv[i], "-exec")) {
        if (i + 1 >= argc) {
        fprintf(2, "find: -exec requires a command\n");
        exit(1);
        }
        exec_args = &argv[i + 1];
        break;
      }
    }
    find(filename, path, exec_args);
    exit(0);
  }
}
  // else { 
  //   char* path = argv[1];
  //   for(int i=2; i<argc; i++)
  //     find(argv[i], path);
  //   exit(0);
  //   for(int i = 2; i < argc; i++) {
  //     if(argc > 3 && strcmp(argv[i], "-exec") == 0) {
  //       if (fork() == 0) {
  //           char *nargv[32];
  //           int i = 0;
  //           char **p = &argv[i];
  //           while (*p != 0) {
  //               nargv[i++] = *p++;
  //           }
  //           // 追加当前文件路径
  //           // nargv[i++] = path;
  //           nargv[i] = 0;
  //           exec(nargv[0], nargv);
  //           exit(1);
  //       }
  //     }
  //     wait(0);
  //     find(argv[i], path, argc, argv);
  //   }
    
  // }


//   else {
//     char* path = argv[1];
//     if (fork() == 0) {
//         char *nargv[32];
//         int i = 0;
//         char **p = &argv[4];   // 从 -exec 后面的命令开始

//         // 拷贝命令部分
//         while (*p != 0) {
//             nargv[i++] = *p;
//             p++;
//         }

//         // 追加当前匹配的文件名
//         // nargv[i++] = path;
//         nargv[i] = 0;

//         exec(nargv[0], nargv);
//         fprintf(2, "exec %s failed\n", nargv[0]);
//         exit(1);
//     }
//     wait(0);
//     find(argv[2], path);
  
// }
// }

// #include "kernel/types.h"
// #include "kernel/stat.h"
// #include "user/user.h"
// #include "kernel/fs.h"
// #include "kernel/fcntl.h"
// #include "kernel/param.h" // 包含 MAXARG

// // 获取文件名的辅助函数
// char*
// getFileName(char *path)
// {
//   char *p = path + strlen(path);
//   while(p >= path && *p != '/')
//     p--;
//   p++;
//   return p;
// }

// // 新增的辅助函数，用于执行 -exec 命令
// void
// run_exec(char* found_path, char** exec_args)
// {
//   char* nargv[MAXARG];
//   int i = 0;
  
//   // 复制命令及其参数到新数组
//   while(exec_args[i] && i < MAXARG - 2){
//     nargv[i] = exec_args[i];
//     i++;
//   }
  
//   // 将找到的文件路径作为最后一个参数添加
//   nargv[i] = found_path;
//   nargv[i+1] = 0; // 新的参数列表必须以 0 结尾

//   if (fork() == 0) {
//     // 子进程执行 exec
//     exec(nargv[0], nargv);
//     // 如果 exec 失败，打印错误并退出
//     fprintf(2, "find: exec %s failed\n", nargv[0]);
//     exit(1);
//   } else {
//     // 父进程等待子进程完成
//     wait(0);
//   }
// }

// // 修正后的 find 函数，现在它接受一个额外的参数来处理 -exec
// void 
// find(char* path, char* filename, char** exec_args) 
// {
//     char buf[512], *p;
//     int fd;
//     struct dirent de;
//     struct stat st;
    
//     if((fd = open(path, O_RDONLY)) < 0){
//         fprintf(2, "find: cannot open %s\n", path);
//         return;
//     }

//     if(fstat(fd, &st) < 0){
//         fprintf(2, "find: cannot stat %s\n", path);
//         close(fd);
//         return;
//     }

//     switch(st.type){
//     case T_FILE:
//         if(strcmp(filename, getFileName(path)) == 0) {
//             if (exec_args) {
//                 // 如果提供了 -exec 参数，调用 run_exec
//                 run_exec(path, exec_args);
//             } else {
//                 // 否则，打印路径
//                 printf("%s\n", path);
//             }
//         }
//         break;

//     case T_DIR:
//         if(strlen(path) + 1 + DIRSIZ + 1 > sizeof(buf)){
//             fprintf(2, "find: path too long\n");
//             break;
//         }
//         strcpy(buf, path);
//         p = buf + strlen(buf);
//         *p++ = '/';
//         while(read(fd, &de, sizeof(de)) == sizeof(de)){
//             if(de.inum == 0)
//                 continue;
//             if(strcmp(de.name, ".") == 0 || strcmp(de.name, "..") == 0)
//                 continue;

//             memmove(p, de.name, DIRSIZ);
//             p[DIRSIZ] = 0;

//             if(stat(buf, &st) < 0){
//                 fprintf(2, "find: cannot stat %s\n", buf);
//                 continue;
//             } 
//             // 递归调用 find
//             find(buf, filename, exec_args);
//         }
//         break;
//     }
//     close(fd);
// }

// // 修正后的 main 函数，负责解析参数
// int
// main(int argc, char *argv[])
// {
//   char* path;
//   char* filename;
//   char** exec_args = 0; // exec 命令的参数列表

//   // 检查参数数量
//   if (argc < 3) {
//     fprintf(2, "usage: find path filename [-exec cmd ...]\n");
//     exit(1);
//   }
  
//   // 确认命令顺序: find path filename -exec cmd
//   path = argv[1];
//   filename = argv[2];

//   // 遍历参数，查找 -exec 关键字
//   // 从第3个参数开始检查，因为argv[0]是find，argv[1]是路径，argv[2]是文件名
//   for (int i = 3; i < argc; i++) {
//     if (strcmp(argv[i], "-exec") == 0) {
//       if (i + 1 >= argc) {
//         fprintf(2, "find: -exec requires a command\n");
//         exit(1);
//       }
//       exec_args = &argv[i + 1];
//       break;
//     }
//   }

//   // 调用 find 函数开始搜索，并把 -exec 参数传递给它
//   find(path, filename, exec_args);
//   exit(0);
// }