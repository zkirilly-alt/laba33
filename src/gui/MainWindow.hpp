#pragma once
#include <gtk/gtk.h>

class MainWindow {
public:
    static void create();
private:
    static void onDestroy(GtkWidget* widget, gpointer data);
};