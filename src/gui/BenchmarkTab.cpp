#include "BenchmarkTab.hpp"
#include <chrono>
#include <memory>
#include <vector>
#include "UnqPtr.hpp"
#include "ShrdPtr.hpp"

GtkWidget* BenchmarkTab::sizeSpin_ = nullptr;
GtkListStore* BenchmarkTab::listStore_ = nullptr;
GtkWidget* BenchmarkTab::progress_ = nullptr;

template <typename F>
static double measure(F&& f) {
    auto t0 = std::chrono::high_resolution_clock::now();
    f();
    auto t1 = std::chrono::high_resolution_clock::now();
    return std::chrono::duration<double>(t1 - t0).count();
}

static void pumpUI() {
    while (gtk_events_pending()) gtk_main_iteration();
}

GtkWidget* BenchmarkTab::create() {
    GtkWidget* box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 6);
    gtk_container_set_border_width(GTK_CONTAINER(box), 8);

    GtkWidget* row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 6);
    gtk_box_pack_start(GTK_BOX(row), gtk_label_new("N ="), FALSE, FALSE, 0);

    sizeSpin_ = gtk_spin_button_new_with_range(1000, 10'000'000, 1000);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(sizeSpin_), 100'000);
    gtk_box_pack_start(GTK_BOX(row), sizeSpin_, FALSE, FALSE, 0);

    GtkWidget* runBtn = gtk_button_new_with_label("Запустить");
    gtk_box_pack_start(GTK_BOX(row), runBtn, FALSE, FALSE, 0);

    progress_ = gtk_progress_bar_new();
    gtk_box_pack_start(GTK_BOX(row), progress_, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(box), row, FALSE, FALSE, 0);

    listStore_ = gtk_list_store_new(5,
        G_TYPE_UINT64, G_TYPE_DOUBLE, G_TYPE_DOUBLE, G_TYPE_DOUBLE, G_TYPE_DOUBLE);

    GtkWidget* treeView = gtk_tree_view_new_with_model(GTK_TREE_MODEL(listStore_));
    const char* titles[] = {"N", "raw (s)", "UnqPtr (s)", "ShrdPtr (s)", "std::shared (s)"};
    for (int i = 0; i < 5; ++i) {
        GtkCellRenderer* r = gtk_cell_renderer_text_new();
        GtkTreeViewColumn* c = gtk_tree_view_column_new_with_attributes(
            titles[i], r, "text", i, nullptr);
        gtk_tree_view_append_column(GTK_TREE_VIEW(treeView), c);
    }
    GtkWidget* scroll = gtk_scrolled_window_new(nullptr, nullptr);
    gtk_container_add(GTK_CONTAINER(scroll), treeView);
    gtk_box_pack_start(GTK_BOX(box), scroll, TRUE, TRUE, 0);

    g_signal_connect(runBtn, "clicked", G_CALLBACK(onRun), nullptr);
    return box;
}

void BenchmarkTab::onRun(GtkButton*, gpointer) {
    std::size_t N = (std::size_t)gtk_spin_button_get_value_as_int(
        GTK_SPIN_BUTTON(sizeSpin_));

    gtk_progress_bar_set_fraction(GTK_PROGRESS_BAR(progress_), 0.0);
    pumpUI();

    double t_raw = measure([&]{
        std::vector<int*> v; v.reserve(N);
        for (std::size_t i = 0; i < N; ++i) v.push_back(new int((int)i));
        for (auto* p : v) delete p;
    });
    gtk_progress_bar_set_fraction(GTK_PROGRESS_BAR(progress_), 0.25);
    pumpUI();

    double t_unq = measure([&]{
        std::vector<smart_ptr::UnqPtr<int>> v; v.reserve(N);
        for (std::size_t i = 0; i < N; ++i)
            v.emplace_back(new int((int)i));
    });
    gtk_progress_bar_set_fraction(GTK_PROGRESS_BAR(progress_), 0.50);
    pumpUI();

    double t_shr = measure([&]{
        std::vector<smart_ptr::ShrdPtr<int>> v; v.reserve(N);
        for (std::size_t i = 0; i < N; ++i)
            v.emplace_back(smart_ptr::UnqPtr<int>(new int((int)i)));
    });
    gtk_progress_bar_set_fraction(GTK_PROGRESS_BAR(progress_), 0.75);
    pumpUI();

    double t_std = measure([&]{
        std::vector<std::shared_ptr<int>> v; v.reserve(N);
        for (std::size_t i = 0; i < N; ++i)
            v.push_back(std::make_shared<int>((int)i));
    });
    gtk_progress_bar_set_fraction(GTK_PROGRESS_BAR(progress_), 1.0);
    pumpUI();

    GtkTreeIter it;
    gtk_list_store_append(GTK_LIST_STORE(listStore_), &it);
    gtk_list_store_set(GTK_LIST_STORE(listStore_), &it,
        0, (guint64)N,
        1, t_raw,
        2, t_unq,
        3, t_shr,
        4, t_std,
        -1);
}