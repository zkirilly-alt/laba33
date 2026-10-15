#pragma once
#include <gtk/gtk.h>
#include <vector>
#include "ShrdPtr.hpp"

class ShrdPtrTab {
public:
    static GtkWidget* create();

private:
    static void onCreate(GtkButton*, gpointer);
    static void onCopy(GtkButton*, gpointer);
    static void onDrop(GtkButton*, gpointer);
    static void onReset(GtkButton*, gpointer);
    static void updateInfo();

    static smart_ptr::ShrdPtr<int> main_;
    static std::vector<smart_ptr::ShrdPtr<int>> copies_;
    static GtkWidget* infoLabel_;
    static GtkWidget* logView_;
};