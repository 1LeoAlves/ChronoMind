#include "ui/profile_view.h"
#include "ui/menu_view.h"
#include <stdio.h>
#include <string.h>

typedef struct {
    GtkWidget *new_username;
    GtkWidget *new_password;
    AppContext *ctx;
} ProfileData;

// Função nativa ODBC para atualizar os dados no SQL Server
static int db_update_profile(DBConnection *db, const char *old_user, const char *new_user, const char *new_pass)
{
    if (!db->connected) return 0;

    SQLHSTMT stmt;
    SQLRETURN ret;
    int sucesso = 0;

    SQLAllocHandle(SQL_HANDLE_STMT, db->dbc, &stmt);

    // Query utilizando parâmetros (?) para evitar quebras com caracteres especiais
    const char *query = "UPDATE [User] SET username = ?, password = ? WHERE username = ?;";

    ret = SQLPrepare(stmt, (SQLCHAR*)query, SQL_NTS);
    if (SQL_SUCCEEDED(ret)) {
        // Vincula as novas entradas e o usuário antigo para a cláusula WHERE
        SQLBindParameter(stmt, 1, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, 64, 0, (SQLPOINTER)new_user, 0, NULL);
        SQLBindParameter(stmt, 2, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, 16, 0, (SQLPOINTER)new_pass, 0, NULL);
        SQLBindParameter(stmt, 3, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, 64, 0, (SQLPOINTER)old_user, 0, NULL);

        ret = SQLExecute(stmt);
        if (SQL_SUCCEEDED(ret)) {
            sucesso = 1;
        }
    }

    SQLFreeHandle(SQL_HANDLE_STMT, stmt);
    return sucesso;
}

static void on_save_profile_clicked(GtkButton *button, gpointer user_data)
{
    ProfileData *data = (ProfileData*) user_data;

    const char *new_user = gtk_editable_get_text(GTK_EDITABLE(data->new_username));
    const char *new_pass = gtk_editable_get_text(GTK_EDITABLE(data->new_password));

    // Executa a atualização na VPS usando o nome antigo salvo no contexto
    if (db_update_profile(data->ctx->db, data->ctx->current_user, new_user, new_pass)) {
        g_print("PERFIL ATUALIZADO COM SUCESSO!\n");
        
        // Atualiza o nome no contexto local para o menu renderizar o nome novo
        strncpy(data->ctx->current_user, new_user, sizeof(data->ctx->current_user) - 1);
        
        // Retorna ao menu principal
        show_menu(data->ctx);
        g_free(data);
    } else {
        g_print("ERRO AO ATUALIZAR PERFIL NA VPS\n");
    }
}

static void on_cancel_profile_clicked(GtkButton *button, gpointer user_data)
{
    AppContext *ctx = (AppContext*) user_data;
    show_menu(ctx);
}

void show_profile_view(AppContext *ctx)
{
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 12);
    gtk_widget_set_margin_top(box, 40);
    gtk_widget_set_margin_bottom(box, 40);
    gtk_widget_set_margin_start(box, 40);
    gtk_widget_set_margin_end(box, 40);

    GtkWidget *title = gtk_label_new("⚙️ EDITAR PERFIL ⚙️");

    GtkWidget *username_entry = gtk_entry_new();
    GtkWidget *password_entry = gtk_entry_new();
    
    // Preenche a caixa de texto com o Usuário atual do jogador
    gtk_editable_set_text(GTK_EDITABLE(username_entry), ctx->current_user);
    gtk_entry_set_placeholder_text(GTK_ENTRY(password_entry), "Nova Senha");
    gtk_entry_set_visibility(GTK_ENTRY(password_entry), FALSE);

    GtkWidget *btn_save = gtk_button_new_with_label("💾 Salvar Alterações");
    GtkWidget *btn_cancel = gtk_button_new_with_label("❌ Cancelar");

    // Aloca estrutura temporária para colher os dados dos inputs no clique
    ProfileData *data = g_new0(ProfileData, 1);
    data->new_username = username_entry;
    data->new_password = password_entry;
    data->ctx = ctx;

    g_signal_connect(btn_save, "clicked", G_CALLBACK(on_save_profile_clicked), data);
    g_signal_connect(btn_cancel, "clicked", G_CALLBACK(on_cancel_profile_clicked), ctx);

    // Empilha os componentes na tela
    gtk_box_append(GTK_BOX(box), title);
    gtk_box_append(GTK_BOX(box), username_entry);
    gtk_box_append(GTK_BOX(box), password_entry);
    gtk_box_append(GTK_BOX(box), btn_save);
    gtk_box_append(GTK_BOX(box), btn_cancel);

    // Renderiza na mesma janela
    gtk_window_set_child(GTK_WINDOW(ctx->window), box);
}