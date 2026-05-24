#ifndef LOGIN_WINDOW_H
#define LOGIN_WINDOW_H

#include <gtk/gtk.h>
#include "ui/dashboard_view.h" // Inclui o dono do AppContext

// Sem estruturas duplicadas aqui! Apenas a função:
void show_login(AppContext *ctx);

#endif