#pragma once
#include <gtk/gtk.h>
#include "UnqPtr.hpp"

class UnqPtrTab {
public:
    static GtkWidget* create();

private:
    static void onCreate(GtkButton*, gpointer);
    static void onRelease(GtkButton*, gpointer);
    static void onReset(GtkButton*, gpointer);
    static void onMove(GtkButton*, gpointer);
    static void updateInfo();

    static smart_ptr::UnqPtr<int> ptr_;
    static GtkWidget* valueLabel_;
    static GtkWidget* statusLabel_;
    static GtkWidget* logView_;
};