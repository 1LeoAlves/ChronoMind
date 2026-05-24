#include "ui/login_view.h"
#include "ui/menu_view.h"
#include "database/connection.h"
#include <stdio.h>
#include <string.h>

// Estrutura auxiliar para a tela de registro
typedef struct {
    GtkWidget *reg_username;
    GtkWidget *reg_password;
    AppContext *ctx;
} RegisterData;

// Estrutura que você já usa no login comum
typedef struct {
    GtkWidget *username;
    GtkWidget *password;
    AppContext *ctx;
} LoginData;

// --- FUNÇÃO SQL DE CADASTRO ---
static int db_register_user(DBConnection *db, const char *username, const char *password)
{
    if (!db->connected) return 0;

    SQLHSTMT stmt;
    SQLRETURN ret;
    int sucesso = 0;

    SQLAllocHandle(SQL_HANDLE_STMT, db->dbc, &stmt);
    
    // Insere na tabela [User]. O id é IDENTITY e o time_stamp é DEFAULT, então o SQL Server faz sozinho!
    const char *query = "INSERT INTO [User] (username, password) VALUES (?, ?);";

    ret = SQLPrepare(stmt, (SQLCHAR*)query, SQL_NTS);
    if (SQL_SUCCEEDED(ret)) {
        SQLBindParameter(stmt, 1, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, 64, 0, (SQLPOINTER)username, 0, NULL);
        SQLBindParameter(stmt, 2, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, 16, 0, (SQLPOINTER)password, 0, NULL);

        ret = SQLExecute(stmt);
        if (SQL_SUCCEEDED(ret)) {
            sucesso = 1;
        }
    }

    SQLFreeHandle(SQL_HANDLE_STMT, stmt);
    return sucesso;
}

// --- CALLBACKS DO CADASTRO ---
static void on_confirm_register_clicked(GtkButton *button, gpointer user_data)
{
    RegisterData *data = (RegisterData*) user_data;
    const char *user = gtk_editable_get_text(GTK_EDITABLE(data->reg_username));
    const char *pass = gtk_editable_get_text(GTK_EDITABLE(data->reg_password));

    if (strlen(user) == 0 || strlen(pass) == 0) {
        g_print("Usuário ou senha não podem ser vazios.\n");
        return;
    }

    if (db_register_user(data->ctx->db, user, pass)) {
        g_print("USUÁRIO CADASTRADO COM SUCESSO NA VPS!\n");
        show_login(data->ctx); // Volta para a tela de login para ele logar
        g_free(data);
    } else {
        g_print("Erro ao cadastrar: Usuário já existe ou falha no banco.\n");
    }
}

static void on_cancel_register_clicked(GtkButton *button, gpointer user_data)
{
    AppContext *ctx = (AppContext*) user_data;
    show_login(ctx); // Apenas volta para o login
}

// --- TELA GRÁFICA DE CADASTRO ---
static void on_go_to_register_clicked(GtkButton *button, gpointer user_data)
{
    AppContext *ctx = (AppContext*) user_data;

    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 12);
    gtk_widget_set_margin_top(box, 40);
    gtk_widget_set_margin_bottom(box, 40);
    gtk_widget_set_margin_start(box, 40);
    gtk_widget_set_margin_end(box, 40);

    GtkWidget *title = gtk_label_new("📝 CRIAR NOVA CONTA 📝");
    
    GtkWidget *user_entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(user_entry), "Escolha um Usuário");

    GtkWidget *pass_entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(pass_entry), "Escolha uma Senha");
    gtk_entry_set_visibility(GTK_ENTRY(pass_entry), FALSE);

    GtkWidget *btn_confirm = gtk_button_new_with_label("💾 Salvar Cadastro");
    GtkWidget *btn_cancel = gtk_button_new_with_label("❌ Voltar");

    RegisterData *data = g_new0(RegisterData, 1);
    data->reg_username = user_entry;
    data->reg_password = pass_entry;
    data->ctx = ctx;

    g_signal_connect(btn_confirm, "clicked", G_CALLBACK(on_confirm_register_clicked), data);
    g_signal_connect(btn_cancel, "clicked", G_CALLBACK(on_cancel_register_clicked), ctx);

    gtk_box_append(GTK_BOX(box), title);
    gtk_box_append(GTK_BOX(box), user_entry);
    gtk_box_append(GTK_BOX(box), pass_entry);
    gtk_box_append(GTK_BOX(box), btn_confirm);
    gtk_box_append(GTK_BOX(box), btn_cancel);

    gtk_window_set_child(GTK_WINDOW(ctx->window), box);
}

// --- CALLBACK ORIGINAL DE LOGIN (Modificado apenas para chamar o menu) ---
static void on_login_clicked(GtkButton *button, gpointer user_data)
{
    LoginData *data = (LoginData*) user_data;
    const char *user = gtk_editable_get_text(GTK_EDITABLE(data->username));
    const char *pass = gtk_editable_get_text(GTK_EDITABLE(data->password));

    if (db_login(data->ctx->db, user, pass)) {
        g_print("LOGIN OK\n");
        strncpy(data->ctx->current_user, user, sizeof(data->ctx->current_user) - 1);
        show_menu(data->ctx);
        g_free(data);
    } else {
        g_print("LOGIN INVALIDO\n");
    }
}

// --- FUNÇÃO PRINCIPAL: MOSTRAR LOGIN ---
void show_login(AppContext *ctx)
{
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 12);
    gtk_widget_set_margin_top(box, 40);
    gtk_widget_set_margin_bottom(box, 40);
    gtk_widget_set_margin_start(box, 40);
    gtk_widget_set_margin_end(box, 40);

    GtkWidget *title = gtk_label_new("🔒 CHRONOMIND - LOGIN 🔒");

    GtkWidget *user_entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(user_entry), "Usuário");

    GtkWidget *pass_entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(pass_entry), "Senha");
    gtk_entry_set_visibility(GTK_ENTRY(pass_entry), FALSE);

    GtkWidget *btn_login = gtk_button_new_with_label("Entrar");
    
    // 🔥 Novo botão para abrir a tela de Cadastro
    GtkWidget *btn_go_register = gtk_button_new_with_label("Criar uma Conta");
    gtk_widget_set_margin_top(btn_go_register, 15);

    LoginData *data = g_new0(LoginData, 1);
    data->username = user_entry;
    data->password = pass_entry;
    data->ctx = ctx;

    g_signal_connect(btn_login, "clicked", G_CALLBACK(on_login_clicked), data);
    g_signal_connect(btn_go_register, "clicked", G_CALLBACK(on_go_to_register_clicked), ctx);

    gtk_box_append(GTK_BOX(box), title);
    gtk_box_append(GTK_BOX(box), user_entry);
    gtk_box_append(GTK_BOX(box), pass_entry);
    gtk_box_append(GTK_BOX(box), btn_login);
    gtk_box_append(GTK_BOX(box), btn_go_register); // Adiciona o botão à tela de login

    gtk_window_set_child(GTK_WINDOW(ctx->window), box);
}