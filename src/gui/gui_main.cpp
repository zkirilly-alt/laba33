#include <gtk/gtk.h>
#include "MainWindow.hpp"

int main(int argc, char* argv[]) {
    gtk_init(&argc, &argv);
    MainWindow::create();
    gtk_main();
    return 0;
}