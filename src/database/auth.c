#include "database/connection.h"
#include <stdio.h>
#include <string.h>

int db_login(DBConnection *db, const char *username, const char *password)
{
    SQLHSTMT stmt;
    SQLRETURN ret;

    SQLCHAR query[256];

    sprintf((char*)query,
    "SELECT COUNT(*) FROM [User] "
    "WHERE username='%s' AND password='%s'",
    username,
    password
    );

    SQLAllocHandle(SQL_HANDLE_STMT, db->dbc, &stmt);

    ret = SQLExecDirect(stmt, query, SQL_NTS);

    if (!SQL_SUCCEEDED(ret)) {
        SQLFreeHandle(SQL_HANDLE_STMT, stmt);
        return 0;
    }

    SQLINTEGER count = 0;
    SQLBindCol(stmt, 1, SQL_C_LONG, &count, 0, NULL);

    // Corrigido: Garante que o Fetch rodou com sucesso antes de fechar o bloco
    int logado = 0;
    if (SQLFetch(stmt) == SQL_SUCCESS || SQLFetch(stmt) == SQL_SUCCESS_WITH_INFO) {
        if (count > 0) {
            logado = 1;
        }
    }

    // Agora sim, limpa a memória com segurança
    SQLFreeHandle(SQL_HANDLE_STMT, stmt);

    return logado;
}