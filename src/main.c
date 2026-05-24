#include <gtk/gtk.h>
#include "ui/main_window.h" // Inclui o cabeçalho correto da janela principal

int main(int argc, char **argv)
{
    GtkApplication *app;
    int status;

    app = gtk_application_new(
        "com.chronomind.app",
        G_APPLICATION_DEFAULT_FLAGS
    );

    // Chamamos a função que está lá no main_window.c para gerenciar a ativação
    g_signal_connect(
        app,
        "activate",
        G_CALLBACK(activate_main_window), // <-- Usando a função do cabeçalho
        NULL
    );

    status = g_application_run(
        G_APPLICATION(app),
        argc,
        argv
    );

    g_object_unref(app);

    return status;
}