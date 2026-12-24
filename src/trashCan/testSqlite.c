#include <stdio.h>
#include <sqlite3.h>

extern long strLen(char * text);

int main()
{
    if(sqlite3_initialize() == SQLITE_OK) {printf("Banco iniciado.\n");} else {printf("PAAREMM FAMÌLIA, PAAAREM A MÁFIA!!!! BOSTA!!!1\nErro ao inicializar o banco de dados.\n");}
    
    sqlite3 * db = NULL;
    sqlite3_open("classe.db", &db);

    sqlite3_stmt * statement = NULL;
    char * query = "SELECT * FROM mathClass;";
    sqlite3_prepare_v2(db, query, (int)strLen(query), &statement, NULL);

    for(;;)
    {
        int stepCode = sqlite3_step(statement);

        // if(!(sqlite3_column_count(statement))) {break;}
        if(stepCode == SQLITE_DONE) {break;}

        printf("Name of the first column: %s\t\tSecond: %s\t\tType of the 1: %d;\t\tType of the 2: %d\nNota: %d\t\tNome: %s\n\n",sqlite3_column_name(statement, 0), sqlite3_column_name(statement, 1), sqlite3_column_type(statement, 0), sqlite3_column_type(statement, 1), sqlite3_column_int(statement, 1), (const char *)sqlite3_column_text(statement, 0));

    }

    sqlite3_close(db);
    sqlite3_shutdown();

    return 0;
}


