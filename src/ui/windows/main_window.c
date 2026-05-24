#include "ui/main_window.h"
#include "ui/login_view.h"
#include "database/connection.h"
#include <stdio.h>

void activate_main_window(GtkApplication *app)
{
    // 1. Aloca o contexto geral do app
    AppContext *ctx = g_new0(AppContext, 1);

    // 2. Aloca e conecta o banco de dados na VPS
    ctx->db = g_new0(DBConnection, 1);
    if (!db_connect(ctx->db)) {
        printf("Erro crítico: Não foi possível conectar ao banco na VPS.\n");
        return;
    }
    
    db_init(ctx->db);

    // 3. Cria a janela principal do ChronoMind
    ctx->window = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(ctx->window), "ChronoMind");
    gtk_window_set_default_size(GTK_WINDOW(ctx->window), 500, 600);

    // 4. Desenha a tela de Login dentro dela
    show_login(ctx);

    // 5. Exibe a janela
    gtk_window_present(GTK_WINDOW(ctx->window));
    
    // O fechamento do banco (db_disconnect) deve ser feito quando a janela for destruída.
    // O GTK gerencia isso monitorando o sinal "destroy" da janela:
    g_signal_connect_swapped(ctx->window, "destroy", G_CALLBACK(db_disconnect), ctx->db);
}