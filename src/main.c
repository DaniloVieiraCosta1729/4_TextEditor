/*
 * 29/11/2026
 * Main.c deve iniciar o servidor e outros módulos do program.
 * */

#include <stdio.h>
#include "notes.h"
#include "server.h"

extern long strLen(char * string);
extern int strCmp(char * wildString, char * domesticString, int length);

int main()
{
    // server(8000);
    char * test = "testando o asm";
    char * equalTest = "testando o asm";
    char * notEqualTest = "Em uma sociedade totalmente utilitaria, onde uma instituicao como a corleone ...";
    long length = strLen(test);
    printf("%ld\n", length);
    if(strCmp(test, equalTest, strLen(equalTest))) {printf("Sim, as strings test e equalTest são iguais.\n");}
    printf("O resultado de strCmp(test, notEqualTest, strLen(notEqualTest)) é %d\n", strCmp(test, notEqualTest, strLen(notEqualTest)));

    return 0;
}
