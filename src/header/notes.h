#ifndef NOTES_H
#define NOTES_H

typedef enum {SAVE, DELETE, OPEN} EndPoints;
void saveNote(const char * name, const char * content);
void deleteNote(const char * name);
void openNote(const char * note, int clientFD);
void selectEndPoint(const char * endPointName, int clientFD);
int getEndPoint(const char * request);

#endif
