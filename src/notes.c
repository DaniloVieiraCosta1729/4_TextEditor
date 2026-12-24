#include <stdio.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/sendfile.h>
#include "notes.h"

void saveNote(const char * name, const char * content);
void deleteNote(const char * name);
void openNote(const char * note, int clientFD);
void selectEndPoint(const char * endPointName, int clientFD);

void saveNote(const char * name, const char * content)
{
    FILE * f = fopen(name, "w");

    fprintf(f, content);

    fclose(f);
}

void deleteNote(const char * note)
{
    unlink(note);
}

void openNote(const char * note, int clientFD)
{
    char header[512] = {0};
    struct stat noteStatus = {0};

    stat(note, &noteStatus);
    size_t size = noteStatus.st_size;
    printf("\n\nTAMANHO DO ARQUIVO: %zu\n\n", size);

    int noteFD = open(note, O_RDONLY);

    sprintf(header, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nContent_Length: %zu\r\nConnection: close\r\n\r\n", size);
    send(clientFD, header, strlen(header), 0);
    sendfile(clientFD, noteFD, NULL, size);

    close(noteFD);
}

int getEndPoint(const char * request)
{
    if(strncmp(request, "save", 4) == 0) {return SAVE;}
    if(strncmp(request, "delete", 6) == 0) {return DELETE;}
    if(strncmp(request, "open", 4) == 0) {return OPEN;}
    return -1;
}

void selectEndPoint(const char * endPointName, int clientFD)
{
    int result = getEndPoint(endPointName);
    switch(result)
    {
        case SAVE:
            {
                saveNote("Teste.txt", "Testandooo.");
                break;
            }
        case DELETE:
            {
                deleteNote("Teste.txt");
                break;
            }
        case OPEN:
            {
                openNote("../static/index.html", clientFD);
                break;
            }
        default:
            printf("Not implemented");
            break;
    }
}

