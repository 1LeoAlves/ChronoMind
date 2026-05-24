#ifndef CONNECTION_H
#define CONNECTION_H

#include <windows.h>

#include <sql.h>
#include <sqlext.h>

typedef struct
{
    SQLHENV env;
    SQLHDBC dbc;

    int connected;

} DBConnection;

int db_connect(DBConnection *db);

void db_init(DBConnection *db);

void db_disconnect(DBConnection *db);

int db_login(DBConnection *db, const char *username, const char *password);
#endif