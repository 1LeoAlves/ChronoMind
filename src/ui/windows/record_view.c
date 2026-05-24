#include "ui/record_view.h"
#include "ui/menu_view.h"
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    GtkWidget *record_entry;
    AppContext *ctx;
} RecordData;

// Função auxiliar ODBC para buscar o ID e inserir o registro na VPS
static int db_insert_record(DBConnection *db, const char *username, int record_value)
{
    if (!db->connected) return 0;

    SQLHSTMT stmt;
    SQLRETURN ret;
    int sucesso = 0;

    SQLAllocHandle(SQL_HANDLE_STMT, db->dbc, &stmt);

    // 🔥 A MÁGICA: Insere direto buscando o ID do usuário na mesma tacada!
    // Se o username não existir, o SELECT não retorna linhas e nada é inserido.
    const char *query = 
        "INSERT INTO Record (id_user, game_record) "
        "SELECT id, ? FROM [User] WHERE username = ?;";

    ret = SQLPrepare(stmt, (SQLCHAR*)query, SQL_NTS);
    if (SQL_SUCCEEDED(ret)) {
        // Vincula o valor do recorde ao primeiro '?' (parâmetro 1)
        SQLBindParameter(stmt, 1, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &record_value, 0, NULL);
        
        // Vincula o username logado ao segundo '?' (parâmetro 2)
        SQLBindParameter(stmt, 2, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, 64, 0, (SQLPOINTER)username, 0, NULL);

        ret = SQLExecute(stmt);
        
        // No ODBC, se o INSERT afetar 1 linha, significa que deu certo!
        if (SQL_SUCCEEDED(ret)) {
            SQLLEN rows_affected = 0;
            SQLRowCount(stmt, &rows_affected);
            if (rows_affected > 0) {
                sucesso = 1;
            }
        }
    }

    SQLFreeHandle(SQL_HANDLE_STMT, stmt);
    return sucesso;
}

static void on_save_record_clicked(GtkButton *button, gpointer user_data)
{
    RecordData *data = (RecordData*) user_data;

    const char *record_text = gtk_editable_get_text(GTK_EDITABLE(data->record_entry));
    int record_value = atoi(record_text); // Converte o texto da caixa para número inteiro

    if (record_value <= 0) {
        g_print("Por favor, insira um valor de recorde válido.\n");
        return;
    }

    // Grava na tabela Record na VPS
    if (db_insert_record(data->ctx->db, data->ctx->current_user, record_value)) {
        g_print("RECORDE GRAVADO COM SUCESSO NA VPS!\n");
        show_menu(data->ctx); // Retorna ao menu
        g_free(data);
    } else {
        g_print("FALHA AO GRAVAR RECORDE NO BANCO\n");
    }
}

static void on_cancel_record_clicked(GtkButton *button, gpointer user_data)
{
    AppContext *ctx = (AppContext*) user_data;
    show_menu(ctx);
}

void show_add_record_view(AppContext *ctx)
{
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 12);
    gtk_widget_set_margin_top(box, 40);
    gtk_widget_set_margin_bottom(box, 40);
    gtk_widget_set_margin_start(box, 40);
    gtk_widget_set_margin_end(box, 40);

    GtkWidget *title = gtk_label_new("➕ ADICIONAR RECORDE MANUAL ➕");
    
    GtkWidget *record_entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(record_entry), "Tempo (em segundos) ou Pontuação");

    GtkWidget *btn_save = gtk_button_new_with_label("💾 Salvar Recorde");
    GtkWidget *btn_cancel = gtk_button_new_with_label("❌ Cancelar");

    RecordData *data = g_new0(RecordData, 1);
    data->record_entry = record_entry;
    data->ctx = ctx;

    g_signal_connect(btn_save, "clicked", G_CALLBACK(on_save_record_clicked), data);
    g_signal_connect(btn_cancel, "clicked", G_CALLBACK(on_cancel_record_clicked), ctx);

    gtk_box_append(GTK_BOX(box), title);
    gtk_box_append(GTK_BOX(box), record_entry);
    gtk_box_append(GTK_BOX(box), btn_save);
    gtk_box_append(GTK_BOX(box), btn_cancel);

    gtk_window_set_child(GTK_WINDOW(ctx->window), box);
}