#include "ui/menu_view.h"
#include "ui/leaderboard_view.h" 
#include <stdio.h>
#include "ui/profile_view.h"
#include "ui/record_view.h"
#include "ui/login_view.h"

static void on_logout_clicked(GtkButton *button, gpointer user_data)
{
    AppContext *ctx = (AppContext*) user_data;
    g_print("Usuário efetuou logoff.\n");
    
    // Limpa a string do usuário atual por segurança
    ctx->current_user[0] = '\0'; 
    
    // Volta para a tela de login
    show_login(ctx); 
}

static void on_add_record_clicked(GtkButton *button, gpointer user_data)
{
    AppContext *ctx = (AppContext*) user_data;
    g_print("Navegando para: Adicionar Recorde Manualmente (Logado como: %s)\n", ctx->current_user);
    show_add_record_view(ctx);
}

static void on_show_leaderboard_clicked(GtkButton *button, gpointer user_data)
{
    AppContext *ctx = (AppContext*) user_data;
    g_print("Navegando para: Leaderboard\n");
    show_leaderboard(ctx);
}

static void on_edit_profile_clicked(GtkButton *button, gpointer user_data)
{
    AppContext *ctx = (AppContext*) user_data;
    g_print("Navegando para: Editar Perfil\n");
    show_profile_view(ctx);
}

void show_menu(AppContext *ctx)
{
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 15);
    gtk_widget_set_margin_top(box, 40);
    gtk_widget_set_margin_bottom(box, 40);
    gtk_widget_set_margin_start(box, 40);
    gtk_widget_set_margin_end(box, 40);

    char welcome_msg[128];
    sprintf(welcome_msg, "Bem-vindo(a), %s!", ctx->current_user);
    GtkWidget *title = gtk_label_new(welcome_msg);
    
    GtkWidget *btn_record = gtk_button_new_with_label("➕ Adicionar Recorde Manualmente");
    GtkWidget *btn_leaderboard = gtk_button_new_with_label("🏆 Mostrar Leaderboard");
    GtkWidget *btn_profile = gtk_button_new_with_label("⚙️ Editar Perfil");
    
    // 🔥 Novo botão de Logout
    GtkWidget *btn_logout = gtk_button_new_with_label("🚪 Sair / Trocar Usuário");
    // Adiciona uma margem para separar visualmente das ações do jogo
    gtk_widget_set_margin_top(btn_logout, 30); 

    g_signal_connect(btn_record, "clicked", G_CALLBACK(on_add_record_clicked), ctx);
    g_signal_connect(btn_leaderboard, "clicked", G_CALLBACK(on_show_leaderboard_clicked), ctx);
    g_signal_connect(btn_profile, "clicked", G_CALLBACK(on_edit_profile_clicked), ctx);
    g_signal_connect(btn_logout, "clicked", G_CALLBACK(on_logout_clicked), ctx); // Conecta o clique

    gtk_box_append(GTK_BOX(box), title);
    gtk_box_append(GTK_BOX(box), btn_record);
    gtk_box_append(GTK_BOX(box), btn_leaderboard);
    gtk_box_append(GTK_BOX(box), btn_profile);
    gtk_box_append(GTK_BOX(box), btn_logout); // Insere na tela

    gtk_window_set_child(GTK_WINDOW(ctx->window), box);
}