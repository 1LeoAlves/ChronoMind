#ifndef DASHBOARD_VIEW_H
#define DASHBOARD_VIEW_H

#include <gtk/gtk.h>
#include "database/connection.h"

typedef struct {
    GtkWidget *window;
    DBConnection *db;
    char current_user[50];
} AppContext;

#endif