#include "ShrdPtrTab.hpp"
#include <cstdlib>
#include <string>

smart_ptr::ShrdPtr<int> ShrdPtrTab::main_;
std::vector<smart_ptr::ShrdPtr<int>> ShrdPtrTab::copies_;
GtkWidget* ShrdPtrTab::infoLabel_ = nullptr;
GtkWidget* ShrdPtrTab::logView_ = nullptr;

static void appendLog2(GtkWidget* view, const std::string& text) {
    GtkTextBuffer* buf = gtk_text_view_get_buffer(GTK_TEXT_VIEW(view));
    GtkTextIter end;
    gtk_text_buffer_get_end_iter(buf, &end);
    gtk_text_buffer_insert(buf, &end, (text + "\n").c_str(), -1);
}

GtkWidget* ShrdPtrTab::create() {
    GtkWidget* box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 6);
    gtk_container_set_border_width(GTK_CONTAINER(box), 8);

    infoLabel_ = gtk_label_new("ShrdPtr: не создан");
    gtk_box_pack_start(GTK_BOX(box), infoLabel_, FALSE, FALSE, 0);

    GtkWidget* row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 6);
    GtkWidget* createBtn = gtk_button_new_with_label("Создать из UnqPtr");
    GtkWidget* copyBtn   = gtk_button_new_with_label("+ Копия");
    GtkWidget* dropBtn   = gtk_button_new_with_label("- Удалить копию");
    GtkWidget* resetBtn  = gtk_button_new_with_label("reset()");
    gtk_box_pack_start(GTK_BOX(row), createBtn, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(row), copyBtn,   FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(row), dropBtn,   FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(row), resetBtn,  FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(box), row, FALSE, FALSE, 0);

    gtk_box_pack_start(GTK_BOX(box),
        gtk_label_new("Журнал операций:"), FALSE, FALSE, 0);

    logView_ = gtk_text_view_new();
    gtk_text_view_set_editable(GTK_TEXT_VIEW(logView_), FALSE);
    GtkWidget* scroll = gtk_scrolled_window_new(nullptr, nullptr);
    gtk_container_add(GTK_CONTAINER(scroll), logView_);
    gtk_box_pack_start(GTK_BOX(box), scroll, TRUE, TRUE, 0);

    g_signal_connect(createBtn, "clicked", G_CALLBACK(onCreate), nullptr);
    g_signal_connect(copyBtn,   "clicked", G_CALLBACK(onCopy),   nullptr);
    g_signal_connect(dropBtn,   "clicked", G_CALLBACK(onDrop),   nullptr);
    g_signal_connect(resetBtn,  "clicked", G_CALLBACK(onReset),  nullptr);

    return box;
}

void ShrdPtrTab::updateInfo() {
    std::string s = "use_count = " + std::to_string(main_.use_count()) +
                    " (копий: " + std::to_string(copies_.size()) + ")";
    gtk_label_set_text(GTK_LABEL(infoLabel_), s.c_str());
}

void ShrdPtrTab::onCreate(GtkButton*, gpointer) {
    if (main_) { appendLog2(logView_, "Уже создан — сначала reset()"); return; }
    int v = std::rand() % 100;
    main_ = smart_ptr::ShrdPtr<int>(
        smart_ptr::UnqPtr<int>(new int(v)));
    appendLog2(logView_, "Создан ShrdPtr на " + std::to_string(v));
    updateInfo();
}

void ShrdPtrTab::onCopy(GtkButton*, gpointer) {
    if (!main_) { appendLog2(logView_, "Нет основного указателя"); return; }
    copies_.push_back(main_);
    appendLog2(logView_, "Добавлена копия");
    updateInfo();
}

void ShrdPtrTab::onDrop(GtkButton*, gpointer) {
    if (copies_.empty()) { appendLog2(logView_, "Копий нет"); return; }
    copies_.pop_back();
    appendLog2(logView_, "Удалена одна копия");
    updateInfo();
}

void ShrdPtrTab::onReset(GtkButton*, gpointer) {
    copies_.clear();
    main_.reset();
    appendLog2(logView_, "reset(): все ссылки сброшены, объект удалён");
    updateInfo();
}