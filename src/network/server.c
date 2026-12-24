#include <sys/socket.h>
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include <netinet/in.h>
#include <unistd.h>
#include "../header/notes.h"
#include "stdlib.h"

char * readStream(int clientFD)
{
    size_t startLength = 4096;
    char * buffer;
}

void server(int port)
{
    int serverFD = socket(AF_INET, SOCK_STREAM, 0);
    if(serverFD < 0) {perror("socket"); return;}

    struct sockaddr_in serverAddr = {0};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(port);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    socklen_t serverLen = sizeof(serverAddr);

    if(bind(serverFD, (struct sockaddr *)&serverAddr, serverLen)) {return;}

    listen(serverFD, 5);

    struct sockaddr clientAddr = {0};
    socklen_t clientLen = sizeof(clientAddr);

    char clientBufferMsg[1024] = {0};

    int run = 1;
    while(run)
    {
       int clientFD = accept(serverFD, &clientAddr, &clientLen);

       read(clientFD, clientBufferMsg, 1023);

       if((clientBufferMsg[5] == 's') && (clientBufferMsg[6] == ' ')){run = 0;}

       printf("\n\n%s\n\n", clientBufferMsg);
       // openNote("../static/index.html", clientFD);
       selectEndPoint(clientBufferMsg + 5, clientFD);

       memset(clientBufferMsg, 0, 1024);

       close(clientFD);
    }

    close(serverFD);
}
