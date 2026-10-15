#include "UnqPtrTab.hpp"
#include <cstdlib>
#include <string>

smart_ptr::UnqPtr<int> UnqPtrTab::ptr_;
GtkWidget* UnqPtrTab::valueLabel_ = nullptr;
GtkWidget* UnqPtrTab::statusLabel_ = nullptr;
GtkWidget* UnqPtrTab::logView_ = nullptr;

static void appendLog(GtkWidget* view, const std::string& text) {
    GtkTextBuffer* buf = gtk_text_view_get_buffer(GTK_TEXT_VIEW(view));
    GtkTextIter end;
    gtk_text_buffer_get_end_iter(buf, &end);
    gtk_text_buffer_insert(buf, &end, (text + "\n").c_str(), -1);
}

GtkWidget* UnqPtrTab::create() {
    GtkWidget* box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 6);
    gtk_container_set_border_width(GTK_CONTAINER(box), 8);

    valueLabel_  = gtk_label_new("ptr: пусто");
    statusLabel_ = gtk_label_new("Статус: владения нет");
    gtk_box_pack_start(GTK_BOX(box), valueLabel_, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(box), statusLabel_, FALSE, FALSE, 0);

    GtkWidget* btnRow = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 6);
    GtkWidget* createBtn  = gtk_button_new_with_label("Создать new int(0..99)");
    GtkWidget* releaseBtn = gtk_button_new_with_label("release()");
    GtkWidget* resetBtn   = gtk_button_new_with_label("reset()");
    GtkWidget* moveBtn    = gtk_button_new_with_label("move");
    gtk_box_pack_start(GTK_BOX(btnRow), createBtn,  FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(btnRow), releaseBtn, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(btnRow), resetBtn,   FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(btnRow), moveBtn,    FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(box), btnRow, FALSE, FALSE, 0);

    gtk_box_pack_start(GTK_BOX(box),
        gtk_label_new("Журнал операций:"), FALSE, FALSE, 0);

    logView_ = gtk_text_view_new();
    gtk_text_view_set_editable(GTK_TEXT_VIEW(logView_), FALSE);
    GtkWidget* scroll = gtk_scrolled_window_new(nullptr, nullptr);
    gtk_container_add(GTK_CONTAINER(scroll), logView_);
    gtk_widget_set_size_request(scroll, -1, 200);
    gtk_box_pack_start(GTK_BOX(box), scroll, TRUE, TRUE, 0);

    g_signal_connect(createBtn,  "clicked", G_CALLBACK(onCreate),  nullptr);
    g_signal_connect(releaseBtn, "clicked", G_CALLBACK(onRelease), nullptr);
    g_signal_connect(resetBtn,   "clicked", G_CALLBACK(onReset),   nullptr);
    g_signal_connect(moveBtn,    "clicked", G_CALLBACK(onMove),    nullptr);

    return box;
}

void UnqPtrTab::updateInfo() {
    if (ptr_) {
        std::string s = "ptr: указывает на " + std::to_string(*ptr_);
        gtk_label_set_text(GTK_LABEL(valueLabel_), s.c_str());
        gtk_label_set_text(GTK_LABEL(statusLabel_), "Статус: владеет объектом");
    } else {
        gtk_label_set_text(GTK_LABEL(valueLabel_), "ptr: пусто");
        gtk_label_set_text(GTK_LABEL(statusLabel_), "Статус: владения нет");
    }
}

void UnqPtrTab::onCreate(GtkButton*, gpointer) {
    if (ptr_) {
        appendLog(logView_, "Объект уже есть — сначала reset()");
        return;
    }
    int v = std::rand() % 100;
    ptr_.reset(new int(v));
    appendLog(logView_, "Создан new int(" + std::to_string(v) + ")");
    updateInfo();
}

void UnqPtrTab::onRelease(GtkButton*, gpointer) {
    if (!ptr_) { appendLog(logView_, "release(): уже пусто"); return; }
    int* raw = ptr_.release();
    appendLog(logView_, "release() вернул " + std::to_string(*raw));
    delete raw;
    updateInfo();
}

void UnqPtrTab::onReset(GtkButton*, gpointer) {
    ptr_.reset();
    appendLog(logView_, "reset(): объект удалён");
    updateInfo();
}

void UnqPtrTab::onMove(GtkButton*, gpointer) {
    if (!ptr_) { appendLog(logView_, "move: нечего перемещать"); return; }
    smart_ptr::UnqPtr<int> other = std::move(ptr_);
    appendLog(logView_, "move: владение передано, other=" +
                        std::to_string(*other));
    updateInfo();
}