#include "ArrayTab.hpp"
#include <string>

smart_ptr::DynamicArray<int> ArrayTab::arr_;
GtkListStore* ArrayTab::listStore_ = nullptr;
GtkWidget* ArrayTab::valueSpin_ = nullptr;
GtkWidget* ArrayTab::logView_ = nullptr;

static void appendLog3(GtkWidget* view, const std::string& text) {
    GtkTextBuffer* buf = gtk_text_view_get_buffer(GTK_TEXT_VIEW(view));
    GtkTextIter end;
    gtk_text_buffer_get_end_iter(buf, &end);
    gtk_text_buffer_insert(buf, &end, (text + "\n").c_str(), -1);
}

GtkWidget* ArrayTab::create() {
    GtkWidget* box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 6);
    gtk_container_set_border_width(GTK_CONTAINER(box), 8);

    GtkWidget* row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 6);
    gtk_box_pack_start(GTK_BOX(row), gtk_label_new("Значение:"), FALSE, FALSE, 0);

    valueSpin_ = gtk_spin_button_new_with_range(-1000, 1000, 1);
    gtk_box_pack_start(GTK_BOX(row), valueSpin_, FALSE, FALSE, 0);

    GtkWidget* addBtn   = gtk_button_new_with_label("push_back(ShrdPtr<int>)");
    GtkWidget* clearBtn = gtk_button_new_with_label("Очистить");
    gtk_box_pack_start(GTK_BOX(row), addBtn,   FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(row), clearBtn, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(box), row, FALSE, FALSE, 0);

    listStore_ = gtk_list_store_new(3, G_TYPE_INT, G_TYPE_INT, G_TYPE_UINT);
    GtkWidget* treeView = gtk_tree_view_new_with_model(GTK_TREE_MODEL(listStore_));
    const char* titles[] = {"idx", "value", "use_count"};
    for (int i = 0; i < 3; ++i) {
        GtkCellRenderer* r = gtk_cell_renderer_text_new();
        GtkTreeViewColumn* c = gtk_tree_view_column_new_with_attributes(
            titles[i], r, "text", i, nullptr);
        gtk_tree_view_append_column(GTK_TREE_VIEW(treeView), c);
    }
    GtkWidget* scroll = gtk_scrolled_window_new(nullptr, nullptr);
    gtk_container_add(GTK_CONTAINER(scroll), treeView);
    gtk_box_pack_start(GTK_BOX(box), scroll, TRUE, TRUE, 0);

    gtk_box_pack_start(GTK_BOX(box),
        gtk_label_new("Журнал:"), FALSE, FALSE, 0);
    logView_ = gtk_text_view_new();
    gtk_text_view_set_editable(GTK_TEXT_VIEW(logView_), FALSE);
    GtkWidget* logScroll = gtk_scrolled_window_new(nullptr, nullptr);
    gtk_container_add(GTK_CONTAINER(logScroll), logView_);
    gtk_widget_set_size_request(logScroll, -1, 150);
    gtk_box_pack_start(GTK_BOX(box), logScroll, FALSE, FALSE, 0);

    g_signal_connect(addBtn,   "clicked", G_CALLBACK(onAdd),   nullptr);
    g_signal_connect(clearBtn, "clicked", G_CALLBACK(onClear), nullptr);

    return box;
}

void ArrayTab::refresh() {
    gtk_list_store_clear(listStore_);
    for (std::size_t i = 0; i < arr_.size(); ++i) {
        GtkTreeIter it;
        gtk_list_store_append(listStore_, &it);
        gtk_list_store_set(listStore_, &it,
            0, (int)i,
            1, *arr_[i],
            2, (unsigned)arr_[i].use_count(),
            -1);
    }
}

void ArrayTab::onAdd(GtkButton*, gpointer) {
    int v = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(valueSpin_));
    arr_.push_back(smart_ptr::ShrdPtr<int>(
        smart_ptr::UnqPtr<int>(new int(v))));
    appendLog3(logView_, "push_back(" + std::to_string(v) +
                         ") — size=" + std::to_string(arr_.size()));
    refresh();
}

void ArrayTab::onClear(GtkButton*, gpointer) {
    arr_ = smart_ptr::DynamicArray<int>();
    appendLog3(logView_, "Массив очищен");
    refresh();
}