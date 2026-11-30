#include <stdio.h>
#include <gtk/gtk.h>
#include <stdlib.h>


#include "button_logic.h"

static void load_css(){
    GtkCssProvider *css_provider = gtk_css_provider_new();

    GFile *file = g_file_new_for_path("styles/style.css");

    gtk_css_provider_load_from_file(css_provider, file);

    gtk_style_context_add_provider_for_display(
        gdk_display_get_default(),
        GTK_STYLE_PROVIDER(css_provider), 
        GTK_STYLE_PROVIDER_PRIORITY_APPLICATION  
    );

    g_object_unref(css_provider);
    g_object_unref(file);
}

static void on_destroy(GtkWindow *window, gpointer user_data){
    CalculatorLogic *calc_logic = (CalculatorLogic *)user_data;

    free(calc_logic);
}



static void on_activate(GtkApplication *app, gpointer user_data){
    GtkWidget *window;
    Calculator *calculator;
    GtkWidget *box;
    GtkWidget *grid;
    
    load_css();
    
    window = gtk_application_window_new(app);
    
    gtk_window_set_title(GTK_WINDOW(window), "Calculator");
    gtk_window_set_default_size(GTK_WINDOW(window), 350, 500);
    
    
    calculator = malloc(sizeof(Calculator));
    if(calculator == NULL) return;
    
    CalculatorLogic *calc_logic = malloc(sizeof(CalculatorLogic));
    if(calc_logic == NULL) return;
    
    calc_logic->first_nuber_entered = FALSE;
    calc_logic->calc_ptr = calculator;
    calc_logic->first_number = 0;
    calc_logic->second_number = 0;

    calculator->entry = gtk_entry_new();
    gtk_widget_add_css_class(calculator->entry, "output");
    calculator->button_9 = gtk_button_new_with_label("9");
    gtk_widget_add_css_class(calculator->button_9, "button_9");
    calculator->button_8 = gtk_button_new_with_label("8");
    gtk_widget_add_css_class(calculator->button_8, "button_8");
    calculator->button_7 = gtk_button_new_with_label("7");
    gtk_widget_add_css_class(calculator->button_7, "button_7");
    calculator->button_6 = gtk_button_new_with_label("6");
    gtk_widget_add_css_class(calculator->button_6, "button_6");
    calculator->button_5 = gtk_button_new_with_label("5");
    gtk_widget_add_css_class(calculator->button_5, "button_5");
    calculator->button_4 = gtk_button_new_with_label("4");
    gtk_widget_add_css_class(calculator->button_4, "button_4");
    calculator->button_3 = gtk_button_new_with_label("3");
    gtk_widget_add_css_class(calculator->button_3, "button_3");
    calculator->button_2 = gtk_button_new_with_label("2");
    gtk_widget_add_css_class(calculator->button_2, "button_2");
    calculator->button_1 = gtk_button_new_with_label("1");
    gtk_widget_add_css_class(calculator->button_1, "button_1");
    calculator->button_0 = gtk_button_new_with_label("0");
    gtk_widget_add_css_class(calculator->button_0, "button_0");
    calculator->button_plus = gtk_button_new_with_label("+");
    gtk_widget_add_css_class(calculator->button_plus, "button_plus");
    calculator->button_minus = gtk_button_new_with_label("-");
    gtk_widget_add_css_class(calculator->button_minus, "button_minus");
    calculator->button_multiply = gtk_button_new_with_label("*");
    gtk_widget_add_css_class(calculator->button_multiply, "button_multiply");
    calculator->button_division = gtk_button_new_with_label("/");
    gtk_widget_add_css_class(calculator->button_division, "button_division");
    calculator->button_result = gtk_button_new_with_label("=");
    gtk_widget_add_css_class(calculator->button_result, "button_result");
    calculator->button_clear = gtk_button_new_with_label("CLEAR");
    gtk_widget_add_css_class(calculator->button_clear, "button_clear");

    g_signal_connect(calculator->button_0, "clicked", G_CALLBACK(on_click_button), calc_logic);
    g_signal_connect(calculator->button_1, "clicked", G_CALLBACK(on_click_button), calc_logic);
    g_signal_connect(calculator->button_2, "clicked", G_CALLBACK(on_click_button), calc_logic);
    g_signal_connect(calculator->button_3, "clicked", G_CALLBACK(on_click_button), calc_logic);
    g_signal_connect(calculator->button_4, "clicked", G_CALLBACK(on_click_button), calc_logic);
    g_signal_connect(calculator->button_5, "clicked", G_CALLBACK(on_click_button), calc_logic);
    g_signal_connect(calculator->button_6, "clicked", G_CALLBACK(on_click_button), calc_logic);
    g_signal_connect(calculator->button_7, "clicked", G_CALLBACK(on_click_button), calc_logic);
    g_signal_connect(calculator->button_8, "clicked", G_CALLBACK(on_click_button), calc_logic);
    g_signal_connect(calculator->button_9, "clicked", G_CALLBACK(on_click_button), calc_logic);

    g_signal_connect(calculator->button_plus, "clicked", G_CALLBACK(on_click_button_plus), calc_logic);
    g_signal_connect(calculator->button_minus, "clicked", G_CALLBACK(on_click_button_minus), calc_logic);
    g_signal_connect(calculator->button_multiply, "clicked", G_CALLBACK(on_click_button_multiply), calc_logic);
    g_signal_connect(calculator->button_division, "clicked", G_CALLBACK(on_click_button_divine), calc_logic);
    g_signal_connect(calculator->button_result, "clicked", G_CALLBACK(on_click_button_result), calc_logic);
    g_signal_connect(calculator->button_clear, "clicked", G_CALLBACK(on_click_button_clear), calc_logic);

    grid = gtk_grid_new();
    box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_grid_set_row_homogeneous(GTK_GRID(grid), TRUE);
    gtk_grid_set_column_homogeneous(GTK_GRID(grid), TRUE);
    
    gtk_grid_attach(GTK_GRID(grid), calculator->entry, 0, 0, 5, 1);
    gtk_grid_attach(GTK_GRID(grid), calculator->button_9, 0, 1, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), calculator->button_8, 1, 1, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), calculator->button_7, 2, 1, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), calculator->button_6, 0, 2, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), calculator->button_5, 1, 2, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), calculator->button_4, 2, 2, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), calculator->button_3, 0, 3, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), calculator->button_2, 1, 3, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), calculator->button_1, 2, 3, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), calculator->button_0, 0, 4, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), calculator->button_result, 1, 4, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), calculator->button_plus, 3, 1, 2, 1);
    gtk_grid_attach(GTK_GRID(grid), calculator->button_minus, 3, 2, 2, 1);
    gtk_grid_attach(GTK_GRID(grid), calculator->button_division, 3, 3, 2, 1);
    gtk_grid_attach(GTK_GRID(grid), calculator->button_multiply, 3, 4, 2, 1);
    gtk_grid_attach(GTK_GRID(grid), calculator->button_clear, 2, 4, 1, 1);

    gtk_box_append(GTK_BOX(box), grid);

    gtk_widget_set_vexpand(grid, TRUE);
    gtk_grid_set_row_spacing(GTK_GRID(grid), 6);
    gtk_grid_set_column_spacing(GTK_GRID(grid), 6);

    gtk_widget_set_margin_top(box, 10);
    gtk_widget_set_margin_bottom(box, 10);
    gtk_widget_set_margin_start(box, 10);
    gtk_widget_set_margin_end(box, 10);
    

    gtk_window_set_child(GTK_WINDOW(window), box);

    g_signal_connect(GTK_WINDOW(window), "destroy", G_CALLBACK(on_destroy), calculator);

    gtk_window_present(GTK_WINDOW(window));
}

int main(int argc, char** argv){
    int status;
    GtkApplication *app;

    app = gtk_application_new("com.ArtijaVoid.calculator", G_APPLICATION_DEFAULT_FLAGS);
    g_signal_connect(G_APPLICATION(app), "activate", G_CALLBACK(on_activate), NULL);
    
    status = g_application_run(G_APPLICATION(app), argc, argv);

    g_object_unref(app);

    return status;
}
