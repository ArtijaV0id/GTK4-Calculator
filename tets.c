#include <gtk/gtk.h>

typedef struct {
    GtkWidget *login_entry;
    GtkWidget *passwd_entry;
    GtkLabel *label;
} LoginData;

typedef struct {
    GtkWidget *box;
    GtkWidget *move_button;
    GObject *g_object;
    LoginData *login_data_obj;
} MoveData;

// --- ФУНКЦІЯ 1: Реакція на кнопку ---
static void on_btn_click(GtkButton *btn, gpointer user_data) {
    LoginData *login_data = (LoginData *)user_data;
   
    const char *login_text = gtk_editable_get_text(GTK_EDITABLE(login_data->login_entry));
    const char *passwd_text = gtk_editable_get_text(GTK_EDITABLE(login_data->passwd_entry));
   
    char *text = g_strdup_printf("Hello!, %s", login_text);

    gtk_label_set_text(login_data->label, text);
    
    // 3. Роздрукуй цей рядок через g_print (використовуй специфікатор %s)
    g_print("Login: %s\nPassword: %s\n", login_text, passwd_text);

    g_free(text);
}

static void on_window_destroy(GtkWindow *window, gpointer user_data){
    LoginData *data = (LoginData *)user_data;

    g_object_unref(data->label);
    free(data);

    g_print("WINDOW DESTOYED!\n");
}

static void on_move_click(GtkButton *btn, gpointer user_data){
    MoveData *obj_data = (MoveData *)user_data;

    // removes the child from parent
    gtk_box_remove(GTK_BOX(obj_data->box), GTK_WIDGET(obj_data->login_data_obj->label)); // -1

    gtk_box_append(GTK_BOX(obj_data->box), GTK_WIDGET(obj_data->login_data_obj->label)); // +1
    // x = 2
}

static void load_css(void){
    GtkCssProvider *css_provider = gtk_css_provider_new();

    const gchar *css = 
        "window {"
        "   background-color: #2e3440;"
        "}"
        ".button1 {"
        "   background-image: none;" /* Overrides default GTK theme gradients */
        "   background-color: #88c0d0;"
        "   color: #2e3440;"
        "   font-weight: bold;"
        "   border-radius: 18px;"
        "   padding: 12px 24px;"
        "}"
        ".button1:hover {"
        "   background-color: #0080ff;"
        "}"
        ".login_label {"
        "   font-weight: bold;"
        "}"
        ".entry1 {"
        "   background: #d62a2a;"
        "   border-radious: 10px;"
        "   width: 100%;"
        "}"
        ".entry2 {"
        "   background: #20b80c;"
        "   border: 10px;"
        "}"
        ".entry1:hover {"
        "   background: #bb1aa0;"
        "}"
        ".entry2:hover {"
        "   background: #bb1aa0;"
        "}";
    
    gtk_css_provider_load_from_string(css_provider, css);

    gtk_style_context_add_provider_for_display(
        gdk_display_get_default(),
        GTK_STYLE_PROVIDER(css_provider),
        GTK_STYLE_PROVIDER_PRIORITY_APPLICATION
    );

    g_object_unref(css_provider);
} 

// --- ФУНКЦІЯ 2: Створення інтерфейсу ---
static void on_activate(GtkApplication *app, gpointer user_data) {
    GtkWidget *window;
    GtkWidget *button1;

    load_css();
   
    
    LoginData *login_data = malloc(sizeof(LoginData));
    MoveData *move_data = malloc(sizeof(MoveData));
    
    // 2. Створи нове вікно, передавши йому app
    window = gtk_application_window_new(app);
    
    // 3. Встанови заголовок вікна "Панель керування" (не забудь про макрос GTK_WINDOW!)
    gtk_window_set_title(GTK_WINDOW(window), "My window");
    
    // 4. Встанови розмір вікна 500 на 400
    gtk_window_set_default_size(GTK_WINDOW(window), 400, 300);
    
    
    GtkWidget *entry1 = gtk_entry_new();
    gtk_widget_add_css_class(entry1, "entry1");
    GtkWidget *entry2 = gtk_entry_new();
    gtk_widget_add_css_class(entry2, "entry2");
    
    login_data->login_entry = entry1;
    login_data->passwd_entry = entry2;
    login_data->label = gtk_label_new("waiting for login..."); // +1
    gtk_widget_add_css_class(login_data->label, "login_label");

    gtk_entry_set_placeholder_text(GTK_ENTRY(entry1), "Enter login...");
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry2), "Enter password...");


    button1 = gtk_button_new_with_label("Login");
    gtk_widget_add_css_class(button1, "button1");
    move_data->move_button = gtk_button_new_with_label("Move label");

    move_data->login_data_obj = login_data;

    move_data->box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_box_append(GTK_BOX(move_data->box), login_data->login_entry);
    gtk_box_append(GTK_BOX(move_data->box), login_data->passwd_entry);
    gtk_box_append(GTK_BOX(move_data->box), button1);
    gtk_box_append(GTK_BOX(move_data->box), login_data->label); // +1 
    gtk_box_append(GTK_BOX(move_data->box), move_data->move_button);

    move_data->g_object = g_object_ref(login_data->label);
   
   
    // 6. Підключи сигнал "clicked" нашої кнопки до функції on_btn_click 
    // (не забудь про G_CALLBACK та NULL в кінці)
    g_signal_connect(button1, "clicked", G_CALLBACK(on_btn_click), login_data);
    g_signal_connect(window, "destroy", G_CALLBACK(on_window_destroy), login_data);
    g_signal_connect(move_data->move_button, "clicked", G_CALLBACK(on_move_click), move_data);

    // 7. Встанови кнопку як дитину (child) вікна
    gtk_window_set_child(GTK_WINDOW(window), move_data->box);

    // 8. Дай команду показати вікно
    gtk_window_present(GTK_WINDOW(window));

}

// --- ФУНКЦІЯ 3: Головна точка входу ---
int main(int argc, char **argv) {
    GtkApplication *app;
    int status;

    // 9. Створи новий додаток (app) з назвою "com.practice.test" та прапорцем G_APPLICATION_DEFAULT_FLAGS
    app = gtk_application_new("com.name.my_name.my_app", G_APPLICATION_DEFAULT_FLAGS);

    // 10. Підключи сигнал "activate" нашого app до функції on_activate
    g_signal_connect(app, "activate", G_CALLBACK(on_activate), NULL);

    // 11. Запусти головний цикл додатку (g_application_run), зберігши результат у змінну status
    status = g_application_run(G_APPLICATION(app), argc, argv);

    // 12. Звільни пам'ять додатку (через unref)
    g_object_unref(app);

    return status;
}