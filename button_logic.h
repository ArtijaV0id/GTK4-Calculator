#include "glibconfig.h"
#include <gtk/gtk.h>
#include <stdbool.h>
#include <stdio.h>

typedef struct {
    GtkWidget *entry;
    GtkWidget *button_0;
    GtkWidget *button_1;
    GtkWidget *button_2;
    GtkWidget *button_3;
    GtkWidget *button_4;
    GtkWidget *button_5;
    GtkWidget *button_6;
    GtkWidget *button_7;
    GtkWidget *button_8;
    GtkWidget *button_9;
    GtkWidget *button_plus;
    GtkWidget *button_minus;
    GtkWidget *button_division;
    GtkWidget *button_multiply;
    GtkWidget *button_result;
    GtkWidget *button_clear;
} Calculator;

typedef struct {
    int first_number;
    int second_number;
    short first_nuber_entered;
    char operation;
    Calculator *calc_ptr;
} CalculatorLogic;

#ifndef BUTTON_LOGIC
#define BUTTON_LOGIC


static void on_click_button(GtkButton *btn, gpointer user_data) {
    CalculatorLogic *calc_logic = (CalculatorLogic *)user_data;

    char *endptr;
    long int number = strtol(gtk_button_get_label(btn), &endptr, 10);

    char str_number[10];
    
    
    if(calc_logic->first_nuber_entered == FALSE) {
        calc_logic->first_number = calc_logic->first_number * 10 + number;
    } else {
        calc_logic->second_number = calc_logic->second_number * 10 + number;
    } 

    if(calc_logic->first_nuber_entered == FALSE)
        snprintf(str_number, sizeof(str_number), "%d", calc_logic->first_number);
    else 
        snprintf(str_number, sizeof(str_number), "%d", calc_logic->second_number);
    gtk_editable_set_text(GTK_EDITABLE(calc_logic->calc_ptr->entry), str_number);
}


static void on_click_button_clear(GtkButton *btn, gpointer user_data) {
    CalculatorLogic *calc_logic = (CalculatorLogic *)user_data;

    gtk_editable_set_text(GTK_EDITABLE(calc_logic->calc_ptr->entry), "");
    calc_logic->first_nuber_entered = FALSE;
    calc_logic->first_number = 0;
    calc_logic->second_number = 0;
}

static void on_click_button_plus(GtkButton *btn, gpointer user_data) {
    CalculatorLogic *calc_logic = (CalculatorLogic *)user_data;

    gtk_editable_set_text(GTK_EDITABLE(calc_logic->calc_ptr->entry), "+");
    calc_logic->operation = '+';
    if(calc_logic->first_nuber_entered == FALSE){
        calc_logic->first_nuber_entered = TRUE;
    }
}

static void on_click_button_minus(GtkButton *btn, gpointer user_data) {
    CalculatorLogic *calc_logic = (CalculatorLogic *)user_data;

    gtk_editable_set_text(GTK_EDITABLE(calc_logic->calc_ptr->entry), "-");
    calc_logic->operation = '-';
    if(calc_logic->first_nuber_entered == FALSE){
        calc_logic->first_nuber_entered = TRUE;
    }
}

static void on_click_button_multiply(GtkButton *btn, gpointer user_data) {
    CalculatorLogic *calc_logic = (CalculatorLogic *)user_data;

    gtk_editable_set_text(GTK_EDITABLE(calc_logic->calc_ptr->entry), "*");
    calc_logic->operation = '*';
    if(calc_logic->first_nuber_entered == FALSE){
        calc_logic->first_nuber_entered = TRUE;
    }    
}

static void on_click_button_divine(GtkButton *btn, gpointer user_data) {
    CalculatorLogic *calc_logic = (CalculatorLogic *)user_data;

    gtk_editable_set_text(GTK_EDITABLE(calc_logic->calc_ptr->entry), "/");
    calc_logic->operation = '/';
    if(calc_logic->first_nuber_entered == FALSE){
        calc_logic->first_nuber_entered = TRUE;
    }

}

static void on_click_button_result(GtkButton *btn, gpointer user_data){
    CalculatorLogic *calc_logic = (CalculatorLogic *)user_data;

    if(calc_logic->operation == '+'){
        int result = calc_logic->first_number + calc_logic->second_number;
        char str[12];

        snprintf(str, sizeof(str), "%d", result);

        gtk_editable_set_text(GTK_EDITABLE(calc_logic->calc_ptr->entry), str);
        calc_logic->first_nuber_entered = FALSE;
        calc_logic->first_number = 0;
        calc_logic->second_number = 0;
    } else if(calc_logic->operation == '-'){
	int result = calc_logic->first_number - calc_logic->second_number;

    	char str[12];

	snprintf(str, sizeof(str), "%d", result);

	gtk_editable_set_text(GTK_EDITABLE(calc_logic->calc_ptr->entry), str);
	calc_logic->first_nuber_entered = FALSE;
        calc_logic->first_number = 0;
        calc_logic->second_number = 0;
    } else if(calc_logic->operation == '*'){
	int result = calc_logic->first_number * calc_logic->second_number;

    	char str[12];

	snprintf(str, sizeof(str), "%d", result);

	gtk_editable_set_text(GTK_EDITABLE(calc_logic->calc_ptr->entry), str);
	calc_logic->first_nuber_entered = FALSE;
        calc_logic->first_number = 0;
        calc_logic->second_number = 0;
    } else if(calc_logic->operation == '/'){
	    int result = 0;
	    if(calc_logic->second_number == 0){
		gtk_editable_set_text(GTK_EDITABLE(calc_logic->calc_ptr->entry), "ERROR: Div by 0!");
		calc_logic->first_nuber_entered = FALSE;
        	calc_logic->first_number = 0;
        	calc_logic->second_number = 0;
	    } else {
		result = calc_logic->first_number / calc_logic->second_number;
		char str[12];

		snprintf(str, sizeof(str), "%d", result);

		gtk_editable_set_text(GTK_EDITABLE(calc_logic->calc_ptr->entry), str);
		calc_logic->first_nuber_entered = FALSE;
	        calc_logic->first_number = 0;
        	calc_logic->second_number = 0;

	    }
      }
}

#endif
