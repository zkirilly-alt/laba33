#pragma once
#include <gtk/gtk.h>
#include "DynamicArray.hpp"

class ArrayTab {
public:
    static GtkWidget* create();

private:
    static void onAdd(GtkButton*, gpointer);
    static void onClear(GtkButton*, gpointer);
    static void refresh();

    static smart_ptr::DynamicArray<int> arr_;
    static GtkListStore* listStore_;
    static GtkWidget* valueSpin_;
    static GtkWidget* logView_;
};