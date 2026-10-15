#pragma once
#include <gtk/gtk.h>

class BenchmarkTab {
public:
    static GtkWidget* create();

private:
    static void onRun(GtkButton*, gpointer);

    static GtkWidget* sizeSpin_;
    static GtkListStore* listStore_; 
    static GtkWidget* progress_;
};