#include "database/connection.h"
#include <stdio.h>

int db_login(DBConnection *db, const char *username, const char *password);

static void show_error(SQLHANDLE handle, SQLSMALLINT type)
{
    SQLCHAR sqlstate[1024];
    SQLCHAR message[1024];

    if (SQLGetDiagRec(
            type,
            handle,
            1,
            sqlstate,
            NULL,
            message,
            sizeof(message),
            NULL
        ) == SQL_SUCCESS)
    {
        printf("SQLSTATE: %s\n", sqlstate);
        printf("ERRO: %s\n", message);
    }
}

int db_connect(DBConnection *db)
{
    SQLRETURN ret;

    db->connected = 0;

    SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &db->env);
    SQLSetEnvAttr(db->env, SQL_ATTR_ODBC_VERSION, (void*)SQL_OV_ODBC3, 0);

    SQLAllocHandle(SQL_HANDLE_DBC, db->env, &db->dbc);

    // STRING DE CONEXÃO CORRIGIDA (Sem Trusted_Connection)
    SQLCHAR connStr[] =
        "DRIVER={ODBC Driver 18 for SQL Server};"
        "SERVER=76.13.174.104,1434;"
        "DATABASE=GeniusDB;"
        "UID=sa;"
        "PWD=Senha123@!456;"
        "TrustServerCertificate=yes;";

    SQLCHAR outstr[1024];
    SQLSMALLINT outstrlen;

    ret = SQLDriverConnect(
        db->dbc,
        NULL,
        connStr,
        SQL_NTS,
        outstr,
        sizeof(outstr),
        &outstrlen,
        SQL_DRIVER_COMPLETE
    );

    if (SQL_SUCCEEDED(ret)) {
        db->connected = 1;
        printf("Conectado ao banco GeniusDB com sucesso!\n");
        return 1;
    } else {
        printf("Falha na conexão com banco!\n");
        show_error(db->dbc, SQL_HANDLE_DBC);
        return 0;
    }
}

void db_disconnect(DBConnection *db)
{
    if (db->connected) {
        SQLDisconnect(db->dbc);
        SQLFreeHandle(SQL_HANDLE_DBC, db->dbc);
        SQLFreeHandle(SQL_HANDLE_ENV, db->env);
        db->connected = 0;
    }
}

// Limpo! Como as tabelas já foram criadas manualmente, não precisamos de comandos SQL aqui.
void db_init(DBConnection *db)
{
    if (!db->connected)
        return;

    printf("Banco de dados integrado e pronto para uso!\n");
}