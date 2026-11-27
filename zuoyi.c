
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/fcntl.h>
#include <pthread.h>
#include <signal.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <sys/select.h>
#define SERV_PORT 8888
#define BUF_LEN 1024
#define MAX_FD FD_SETSIZE
int main(void)
{
    int serv_fd;
    struct sockaddr_in serv_addr;
    socklen_t addrlen = sizeof(serv_addr);
    serv_fd = socket(AF_INET, SOCK_STREAM, 0);
    memset(&serv_addr, 0, addrlen);
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    serv_addr.sin_port = htons(SERV_PORT);
    
    bind(serv_fd, (struct sockaddr *)&serv_addr, addrlen);
     listen(serv_fd, 5);
      fd_set set;
    fd_set oset;
    int client_io_array[MAX_FD];
    int maxfd = serv_fd;
    int i;
    int readynum;
    for (i = 0; i < MAX_FD; i++)
        {
        client_io_array[i] = -1;
                    }
     while (1)
         {
                 FD_ZERO(&set);
                FD_SET(serv_fd, &set);

           for (i = 0; i < MAX_FD; i++)
                   {
            if (client_io_array[i] != -1)
                     {
        FD_SET(client_io_array[i], &set);
                                                                       } }
    oset = set;
    readynum = select(maxfd + 1, &oset, NULL, NULL, NULL);
    if (readynum > 0)
            {
    if (FD_ISSET(serv_fd, &oset))
        {
        int cli_fd = accept(serv_fd, NULL, NULL);
    for (i = 0; i < MAX_FD; i++)                                            {
                                                                             if (client_io_array[i] == -1){
         client_io_array[i] = cli_fd;
        break;                                                           }                                                                                                                                          }
         if (cli_fd > maxfd){
          maxfd = cli_fd;  }
          }
         for (i = 0; i < MAX_FD; i++){
         int clifd = client_io_array[i];
        if (clifd == -1) continue;
      if (FD_ISSET(clifd, &oset)){
      char buf[BUF_LEN] = {0};
    int ret = recv(clifd, buf, BUF_LEN - 1, 0);
     if (ret <= 0){
      close(clifd);
    client_io_array[i] = -1;
     continue;}
     send(clifd, buf, ret, 0);
         }
          }
    }
}
    close(serv_fd);
    return 0;
}
