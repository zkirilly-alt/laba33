#include "MainWindow.hpp"
#include "UnqPtrTab.hpp"
#include "ShrdPtrTab.hpp"
#include "ArrayTab.hpp"
#include "BenchmarkTab.hpp"

void MainWindow::onDestroy(GtkWidget*, gpointer) {
    gtk_main_quit();
}

void MainWindow::create() {
    GtkWidget* window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(window),
        "Smart Pointers — Lab 1 (вариант 2)");
    gtk_window_set_default_size(GTK_WINDOW(window), 960, 640);
    g_signal_connect(window, "destroy", G_CALLBACK(onDestroy), nullptr);

    GtkWidget* notebook = gtk_notebook_new();
    gtk_container_add(GTK_CONTAINER(window), notebook);

    gtk_notebook_append_page(GTK_NOTEBOOK(notebook),
        UnqPtrTab::create(),     gtk_label_new("UnqPtr"));
    gtk_notebook_append_page(GTK_NOTEBOOK(notebook),
        ShrdPtrTab::create(),    gtk_label_new("ShrdPtr"));
    gtk_notebook_append_page(GTK_NOTEBOOK(notebook),
        ArrayTab::create(),      gtk_label_new("DynamicArray"));
    gtk_notebook_append_page(GTK_NOTEBOOK(notebook),
        BenchmarkTab::create(),  gtk_label_new("Benchmark"));

    gtk_widget_show_all(window);
}