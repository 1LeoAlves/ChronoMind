#include "ui/login_view.h" // Importa o AppContext para usar a mesma janela
#include "ui/menu_view.h"  // 🔥 IMPORTANTE: Adicionado para conhecer a função show_menu
#include <stdio.h>

static void load_ranking(DBConnection *db, GtkWidget *box)
{
    SQLHSTMT stmt;
    SQLAllocHandle(SQL_HANDLE_STMT, db->dbc, &stmt);

    // CHAMANDO A SUA PROCEDURE DA VPS (Ela já faz toda a lógica e traz o username)
    SQLCHAR query[] = "{CALL PR_SINCY_RANK}";

    if (SQLExecDirect(stmt, query, SQL_NTS) == SQL_SUCCESS)
    {
        SQLCHAR username[64];
        SQLINTEGER user_record;

        // Vincula as colunas que a Procedure devolve:
        // Coluna 2 é o U.username e Coluna 3 é o R.user_record
        SQLBindCol(stmt, 2, SQL_C_CHAR, username, sizeof(username), NULL);
        SQLBindCol(stmt, 3, SQL_C_LONG, &user_record, 0, NULL);

        while (SQLFetch(stmt) == SQL_SUCCESS)
        {
            // 🔥 CÁLCULO DE CONVERSÃO: Transforma segundos brutos em HH:MM:SS
            int horas = user_record / 3600;
            int minutos = (user_record % 3600) / 60;
            int segundos = user_record % 60;

            // Criamos uma string apenas para armazenar o tempo formatado
            char formatted_time[16];
            sprintf(formatted_time, "%02d:%02d:%02d", horas, minutos, segundos);

            char line[256];
            // Agora exibimos o tempo no formato bonito 00:00:00 em vez de "X segundos"
            sprintf(line, " %s  -  ⏱️ %s", username, formatted_time);

            GtkWidget *label = gtk_label_new(line);
            gtk_widget_set_margin_top(label, 5);
            gtk_box_append(GTK_BOX(box), label);
        }
    } else {
        GtkWidget *error_label = gtk_label_new("Falha ao carregar dados do ranking da VPS.");
        gtk_box_append(GTK_BOX(box), error_label);
    }

    SQLFreeHandle(SQL_HANDLE_STMT, stmt);
}

// 🔥 CALLBACK: Função executada ao clicar no botão "Voltar"
static void on_back_to_menu_clicked(GtkButton *button, gpointer user_data)
{
    AppContext *ctx = (AppContext*) user_data;
    show_menu(ctx); // Redesenha o menu principal na mesma janela!
}

// Essa é a função chamada pelo login_view.c após o LOGIN OK ou pelo menu
void show_leaderboard(AppContext *ctx)
{
    // Criamos a estrutura visual para o Ranking
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 12);
    gtk_widget_set_margin_top(box, 40);
    gtk_widget_set_margin_bottom(box, 40);
    gtk_widget_set_margin_start(box, 40);
    gtk_widget_set_margin_end(box, 40);

    // --- SEÇÃO DO BOTÃO RETORNAR ---
    // Adiciona uma margem superior para afastar o botão da lista do ranking
    GtkWidget *btn_back = gtk_button_new_with_label("⬅️ Voltar ao Menu");
    gtk_widget_set_margin_top(btn_back, 20);

    GtkWidget *title = gtk_label_new("🏆 CHRONOMIND - LEADERBOARD 🏆");
    gtk_box_append(GTK_BOX(box), title);

    // Carrega os dados reais da VPS e adiciona no box
    load_ranking(ctx->db, box);
    
    // Conecta o evento de clique e passa o contexto geral (ctx) adiante
    g_signal_connect(btn_back, "clicked", G_CALLBACK(on_back_to_menu_clicked), ctx);
    gtk_box_append(GTK_BOX(box), btn_back);
    // -------------------------------

    // 🔥 A MÁGICA: Substitui o conteúdo atual pelo ranking na MESMA janela!
    gtk_window_set_child(GTK_WINDOW(ctx->window), box);
}