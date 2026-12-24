#include <stdio.h>
#include <sqlite3.h>
#include <string.h>
#include <assert.h>

extern long strLen(char * text);

int main(int c, char * argv[])
{
    if(c != 3) {printf("Usage: %s <db> <name>\n", argv[0]); return 0;}

    if(sqlite3_initialize() != SQLITE_OK){printf("Couldn't start the db lib.\n"); sqlite3_shutdown(); return 0;}

    sqlite3 * db = NULL;
    if(sqlite3_open(argv[1], &db) != SQLITE_OK) {printf("Couldn't open the %s database.\n",argv[1]); sqlite3_close(db); sqlite3_shutdown(); return 0;}
    char query[256] = {0};
    sprintf(query, "SELECT * FROM mathClass WHERE nome='%s';", argv[2]);

    sqlite3_stmt * statement = NULL;
    sqlite3_prepare_v2(db, query, (int)strLen(query), &statement, NULL);

    int stepCode = 0;

    /*
    for(;;)
    {
        stepCode = sqlite3_step(statement);

        if(stepCode == SQLITE_DONE) {break;}

        printf("A nota de %s é %d\n", sqlite3_column_text(statement, 0), sqlite3_column_int(statement, 1));
    }
    */

    stepCode = sqlite3_step(statement);

    assert(stepCode != SQLITE_DONE);
    
    printf("A nota de %s é %d\n", sqlite3_column_text(statement, 0), sqlite3_column_int(statement, 1));

    sqlite3_finalize(statement);
    sqlite3_close(db);
    sqlite3_shutdown();

    return 0;
}
