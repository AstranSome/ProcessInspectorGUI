/**
 * @file gui_main.c
 * @brief GTK3 GUI for Process Inspector
 * 
 * This file provides a graphical user interface for the process inspector tool
 * using GTK3. It integrates the existing process_create, process_info, and
 * process_edit functionality into a user-friendly GUI.
 */

#include <gtk/gtk.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "../include/process_create.h"
#include "../include/process_info.h"
#include "../include/process_edit.h"
#include "../include/utils.h"

#define APP_TITLE "Process Inspector"
#define APP_VERSION "1.0.0 GUI"

// Global widgets
typedef struct {
    GtkWidget *window;
    GtkWidget *notebook;
    
    // Process Info Tab
    GtkWidget *info_pid_entry;
    GtkWidget *info_text_view;
    GtkTextBuffer *info_buffer;
    
    // Process Create Tab
    GtkWidget *create_program_entry;
    GtkWidget *create_args_entry;
    GtkWidget *create_output_view;
    GtkTextBuffer *create_buffer;
    
    // Process Edit Tab
    GtkWidget *edit_pid_entry;
    GtkWidget *edit_param_combo;
    GtkWidget *edit_value_entry;
    GtkWidget *edit_output_view;
    GtkTextBuffer *edit_buffer;
    
    // Process List Tab
    GtkWidget *process_list_view;
    GtkListStore *process_list_store;
    
} AppWidgets;

/**
 * @brief Append text to a text buffer
 */
void append_to_buffer(GtkTextBuffer *buffer, const char *text) {
    GtkTextIter iter;
    gtk_text_buffer_get_end_iter(buffer, &iter);
    gtk_text_buffer_insert(buffer, &iter, text, -1);
}

/**
 * @brief Clear text buffer
 */
void clear_buffer(GtkTextBuffer *buffer) {
    gtk_text_buffer_set_text(buffer, "", 0);
}

/**
 * @brief Callback for Process Info - Get Info button
 */
void on_get_info_clicked(GtkWidget *widget, gpointer data) {
    AppWidgets *app = (AppWidgets *)data;
    const char *pid_str = gtk_entry_get_text(GTK_ENTRY(app->info_pid_entry));
    
    clear_buffer(app->info_buffer);
    
    if (strlen(pid_str) == 0) {
        append_to_buffer(app->info_buffer, "Error: Please enter a PID\n");
        return;
    }
    
    pid_t pid = atoi(pid_str);
    if (pid <= 0) {
        append_to_buffer(app->info_buffer, "Error: Invalid PID\n");
        return;
    }
    
    // Redirect stdout to capture output
    char output[8192];
    FILE *fp = tmpfile();
    if (!fp) {
        append_to_buffer(app->info_buffer, "Error: Cannot create temporary file\n");
        return;
    }
    
    int saved_stdout = dup(STDOUT_FILENO);
    dup2(fileno(fp), STDOUT_FILENO);
    
    // Call the process_info function
    int result = process_info_main(pid);
    
    // Restore stdout
    fflush(stdout);
    dup2(saved_stdout, STDOUT_FILENO);
    close(saved_stdout);
    
    // Read captured output
    rewind(fp);
    size_t nread = fread(output, 1, sizeof(output) - 1, fp);
    output[nread] = '\0';
    fclose(fp);
    
    if (result == 0) {
        append_to_buffer(app->info_buffer, output);
    } else {
        char error_msg[256];
        snprintf(error_msg, sizeof(error_msg), 
                "Error: Failed to get process information for PID %d\n"
                "Make sure the process exists and you have permission to access it.\n", pid);
        append_to_buffer(app->info_buffer, error_msg);
    }
}

/**
 * @brief Callback for Process Create - Create button
 */
void on_create_process_clicked(GtkWidget *widget, gpointer data) {
    AppWidgets *app = (AppWidgets *)data;
    const char *program = gtk_entry_get_text(GTK_ENTRY(app->create_program_entry));
    const char *args_str = gtk_entry_get_text(GTK_ENTRY(app->create_args_entry));
    
    clear_buffer(app->create_buffer);
    
    if (strlen(program) == 0) {
        append_to_buffer(app->create_buffer, "Error: Please enter a program path\n");
        return;
    }
    
    // Parse arguments
    char *args_copy = strdup(args_str);
    char *argv[64];
    int argc = 0;
    
    argv[argc++] = strdup(program);
    
    if (strlen(args_str) > 0) {
        char *token = strtok(args_copy, " ");
        while (token != NULL && argc < 63) {
            argv[argc++] = strdup(token);
            token = strtok(NULL, " ");
        }
    }
    argv[argc] = NULL;
    
    // Create the process
    pid_t pid = create_process(program, argv, argc);
    
    // Free allocated memory
    for (int i = 0; i < argc; i++) {
        free(argv[i]);
    }
    free(args_copy);
    
    if (pid > 0) {
        char msg[256];
        snprintf(msg, sizeof(msg), "Success! Created process with PID: %d\n", pid);
        append_to_buffer(app->create_buffer, msg);
    } else {
        append_to_buffer(app->create_buffer, "Error: Failed to create process\n");
    }
}

/**
 * @brief Callback for Process Edit - Edit button
 */
void on_edit_process_clicked(GtkWidget *widget, gpointer data) {
    AppWidgets *app = (AppWidgets *)data;
    const char *pid_str = gtk_entry_get_text(GTK_ENTRY(app->edit_pid_entry));
    const char *param = gtk_combo_box_text_get_active_text(GTK_COMBO_BOX_TEXT(app->edit_param_combo));
    const char *value_str = gtk_entry_get_text(GTK_ENTRY(app->edit_value_entry));
    
    clear_buffer(app->edit_buffer);
    
    if (strlen(pid_str) == 0 || !param || strlen(value_str) == 0) {
        append_to_buffer(app->edit_buffer, "Error: Please fill all fields\n");
        if (param) g_free((gpointer)param);
        return;
    }
    
    pid_t pid = atoi(pid_str);
    if (pid <= 0) {
        append_to_buffer(app->edit_buffer, "Error: Invalid PID\n");
        g_free((gpointer)param);
        return;
    }
    
    // Check for dangerous operations and show confirmation
    int proceed = 1;
    if (strcmp(param, "signal") == 0) {
        int signal_num = atoi(value_str);
        if (signal_num == SIGKILL || signal_num == SIGTERM || signal_num == SIGSTOP || signal_num == SIGABRT) {
            GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(app->window),
                GTK_DIALOG_MODAL | GTK_DIALOG_DESTROY_WITH_PARENT,
                GTK_MESSAGE_WARNING, GTK_BUTTONS_OK_CANCEL,
                "Warning: Signal %d (%s) may terminate or stop the process. Continue?",
                signal_num, strsignal(signal_num));
            if (gtk_dialog_run(GTK_DIALOG(dialog)) != GTK_RESPONSE_OK) {
                proceed = 0;
            }
            gtk_widget_destroy(dialog);
        }
    } else if (strcmp(param, "limits") == 0) {
        GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(app->window),
            GTK_DIALOG_MODAL | GTK_DIALOG_DESTROY_WITH_PARENT,
            GTK_MESSAGE_WARNING, GTK_BUTTONS_OK_CANCEL,
            "Warning: Modifying resource limits can affect system stability and process behavior. Continue?");
        if (gtk_dialog_run(GTK_DIALOG(dialog)) != GTK_RESPONSE_OK) {
            proceed = 0;
        }
        gtk_widget_destroy(dialog);
    }

    if (!proceed) {
        g_free((gpointer)param);
        return;
    }

    // Prepare arguments for process_edit_main
    char *argv[3];
    argv[0] = strdup(pid_str);
    argv[1] = strdup(param);
    argv[2] = strdup(value_str);

    // Redirect stdout to capture output
    char output[4096];
    FILE *fp = tmpfile();
    if (!fp) {
        append_to_buffer(app->edit_buffer, "Error: Cannot create temporary file\n");
        free(argv[0]); free(argv[1]); free(argv[2]);
        g_free((gpointer)param);
        return;
    }

    int saved_stdout = dup(STDOUT_FILENO);
    dup2(fileno(fp), STDOUT_FILENO);

    // Call the process_edit function
    int result = process_edit_main(3, argv);

    // Restore stdout
    fflush(stdout);
    dup2(saved_stdout, STDOUT_FILENO);
    close(saved_stdout);

    // Read captured output
    rewind(fp);
    size_t nread = fread(output, 1, sizeof(output) - 1, fp);
    output[nread] = '\0';
    fclose(fp);

    if (result == 0) {
        append_to_buffer(app->edit_buffer, "Success! Process parameter updated.\n");
        if (strlen(output) > 0) {
            append_to_buffer(app->edit_buffer, output);
        }
    } else {
        char error_msg[512];
        snprintf(error_msg, sizeof(error_msg),
                "Error: Failed to edit process parameter\n%s", output);
        append_to_buffer(app->edit_buffer, error_msg);
    }

    free(argv[0]); free(argv[1]); free(argv[2]);
    g_free((gpointer)param);
}

/**
 * @brief Load running processes into the list view
 */
void on_refresh_processes_clicked(GtkWidget *widget, gpointer data) {
    AppWidgets *app = (AppWidgets *)data;
    
    // Clear the list
    gtk_list_store_clear(app->process_list_store);
    
    // Read /proc directory
    FILE *fp = popen("ps aux --sort=-%mem | head -n 50", "r");
    if (!fp) {
        return;
    }
    
    char line[512];
    int line_num = 0;
    while (fgets(line, sizeof(line), fp)) {
        if (line_num++ == 0) continue; // Skip header
        
        // Parse ps output
        char user[32], pid[16], cpu[16], mem[16], vsz[16], rss[16];
        char stat[8], start[16], time[16], command[256];
        
        int parsed = sscanf(line, "%s %s %s %s %s %s %s %s %s %[^\n]",
                          user, pid, cpu, mem, vsz, rss, stat, start, time, command);
        
        if (parsed >= 10) {
            GtkTreeIter iter;
            gtk_list_store_append(app->process_list_store, &iter);
            gtk_list_store_set(app->process_list_store, &iter,
                             0, pid,
                             1, user,
                             2, cpu,
                             3, mem,
                             4, command,
                             -1);
        }
    }
    
    pclose(fp);
}

/**
 * @brief Create Process Info tab
 */
GtkWidget* create_info_tab(AppWidgets *app) {
    GtkWidget *vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_container_set_border_width(GTK_CONTAINER(vbox), 10);
    
    // PID entry
    GtkWidget *hbox = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);
    GtkWidget *label = gtk_label_new("Process ID (PID):");
    app->info_pid_entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(app->info_pid_entry), "Enter PID (e.g., 1234)");
    GtkWidget *button = gtk_button_new_with_label("Get Process Info");
    g_signal_connect(button, "clicked", G_CALLBACK(on_get_info_clicked), app);
    
    gtk_box_pack_start(GTK_BOX(hbox), label, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(hbox), app->info_pid_entry, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(hbox), button, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(vbox), hbox, FALSE, FALSE, 0);
    
    // Output text view
    GtkWidget *scrolled = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scrolled),
                                  GTK_POLICY_AUTOMATIC, GTK_POLICY_AUTOMATIC);
    
    app->info_text_view = gtk_text_view_new();
    gtk_text_view_set_editable(GTK_TEXT_VIEW(app->info_text_view), FALSE);
    gtk_text_view_set_monospace(GTK_TEXT_VIEW(app->info_text_view), TRUE);
    app->info_buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(app->info_text_view));
    
    gtk_container_add(GTK_CONTAINER(scrolled), app->info_text_view);
    gtk_box_pack_start(GTK_BOX(vbox), scrolled, TRUE, TRUE, 0);
    
    return vbox;
}

/**
 * @brief Create Process Create tab
 */
GtkWidget* create_create_tab(AppWidgets *app) {
    GtkWidget *vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_container_set_border_width(GTK_CONTAINER(vbox), 10);
    
    // Program entry
    GtkWidget *hbox1 = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);
    GtkWidget *label1 = gtk_label_new("Program Path:");
    app->create_program_entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(app->create_program_entry), "/bin/ls");
    
    gtk_box_pack_start(GTK_BOX(hbox1), label1, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(hbox1), app->create_program_entry, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(vbox), hbox1, FALSE, FALSE, 0);
    
    // Arguments entry
    GtkWidget *hbox2 = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);
    GtkWidget *label2 = gtk_label_new("Arguments:");
    app->create_args_entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(app->create_args_entry), "-la /tmp");
    
    gtk_box_pack_start(GTK_BOX(hbox2), label2, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(hbox2), app->create_args_entry, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(vbox), hbox2, FALSE, FALSE, 0);
    
    // Create button
    GtkWidget *button = gtk_button_new_with_label("Create Process");
    g_signal_connect(button, "clicked", G_CALLBACK(on_create_process_clicked), app);
    gtk_box_pack_start(GTK_BOX(vbox), button, FALSE, FALSE, 0);
    
    // Output text view
    GtkWidget *scrolled = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scrolled),
                                  GTK_POLICY_AUTOMATIC, GTK_POLICY_AUTOMATIC);
    
    app->create_output_view = gtk_text_view_new();
    gtk_text_view_set_editable(GTK_TEXT_VIEW(app->create_output_view), FALSE);
    gtk_text_view_set_monospace(GTK_TEXT_VIEW(app->create_output_view), TRUE);
    app->create_buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(app->create_output_view));
    
    gtk_container_add(GTK_CONTAINER(scrolled), app->create_output_view);
    gtk_box_pack_start(GTK_BOX(vbox), scrolled, TRUE, TRUE, 0);
    
    return vbox;
}

/**
 * @brief Create Process Edit tab
 */
GtkWidget* create_edit_tab(AppWidgets *app) {
    GtkWidget *vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_container_set_border_width(GTK_CONTAINER(vbox), 10);
    
    // PID entry
    GtkWidget *hbox1 = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);
    GtkWidget *label1 = gtk_label_new("Process ID (PID):");
    app->edit_pid_entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(app->edit_pid_entry), "Enter PID");
    
    gtk_box_pack_start(GTK_BOX(hbox1), label1, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(hbox1), app->edit_pid_entry, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(vbox), hbox1, FALSE, FALSE, 0);
    
    // Parameter combo box
    GtkWidget *hbox2 = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);
    GtkWidget *label2 = gtk_label_new("Parameter:");
    GtkListStore *param_store = gtk_list_store_new(1, G_TYPE_STRING);
    GtkTreeIter iter;

    gtk_list_store_append(param_store, &iter);
    gtk_list_store_set(param_store, &iter, 0, "priority", -1);

    gtk_list_store_append(param_store, &iter);
    gtk_list_store_set(param_store, &iter, 0, "nice", -1);

    gtk_list_store_append(param_store, &iter);
    gtk_list_store_set(param_store, &iter, 0, "signal", -1);

    gtk_list_store_append(param_store, &iter);
    gtk_list_store_set(param_store, &iter, 0, "affinity", -1);

    gtk_list_store_append(param_store, &iter);
    gtk_list_store_set(param_store, &iter, 0, "limits", -1);

    app->edit_param_combo = gtk_combo_box_new_with_model_and_entry(GTK_TREE_MODEL(param_store));
    gtk_combo_box_set_entry_text_column(GTK_COMBO_BOX(app->edit_param_combo), 0);
    gtk_combo_box_set_active(GTK_COMBO_BOX(app->edit_param_combo), 0);
    
    gtk_box_pack_start(GTK_BOX(hbox2), label2, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(hbox2), app->edit_param_combo, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(vbox), hbox2, FALSE, FALSE, 0);
    
    // Value entry
    GtkWidget *hbox3 = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);
    GtkWidget *label3 = gtk_label_new("Value:");
    app->edit_value_entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(app->edit_value_entry), "e.g., 10 (priority), 9 (signal), 0x1 (affinity), cpu:1000:2000 (limits)");
    
    gtk_box_pack_start(GTK_BOX(hbox3), label3, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(hbox3), app->edit_value_entry, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(vbox), hbox3, FALSE, FALSE, 0);
    
    // Edit button
    GtkWidget *button = gtk_button_new_with_label("Edit Process");
    g_signal_connect(button, "clicked", G_CALLBACK(on_edit_process_clicked), app);
    gtk_box_pack_start(GTK_BOX(vbox), button, FALSE, FALSE, 0);
    
    // Output text view
    GtkWidget *scrolled = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scrolled),
                                  GTK_POLICY_AUTOMATIC, GTK_POLICY_AUTOMATIC);
    
    app->edit_output_view = gtk_text_view_new();
    gtk_text_view_set_editable(GTK_TEXT_VIEW(app->edit_output_view), FALSE);
    gtk_text_view_set_monospace(GTK_TEXT_VIEW(app->edit_output_view), TRUE);
    app->edit_buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(app->edit_output_view));
    
    gtk_container_add(GTK_CONTAINER(scrolled), app->edit_output_view);
    gtk_box_pack_start(GTK_BOX(vbox), scrolled, TRUE, TRUE, 0);
    
    return vbox;
}

/**
 * @brief Create Process List tab
 */
GtkWidget* create_list_tab(AppWidgets *app) {
    GtkWidget *vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_container_set_border_width(GTK_CONTAINER(vbox), 10);
    
    // Refresh button
    GtkWidget *button = gtk_button_new_with_label("Refresh Process List");
    g_signal_connect(button, "clicked", G_CALLBACK(on_refresh_processes_clicked), app);
    gtk_box_pack_start(GTK_BOX(vbox), button, FALSE, FALSE, 0);
    
    // Create list store
    app->process_list_store = gtk_list_store_new(5, 
        G_TYPE_STRING,  // PID
        G_TYPE_STRING,  // User
        G_TYPE_STRING,  // CPU%
        G_TYPE_STRING,  // MEM%
        G_TYPE_STRING   // Command
    );
    
    // Create tree view
    app->process_list_view = gtk_tree_view_new_with_model(GTK_TREE_MODEL(app->process_list_store));
    
    // Add columns
    GtkCellRenderer *renderer = gtk_cell_renderer_text_new();
    
    GtkTreeViewColumn *col_pid = gtk_tree_view_column_new_with_attributes(
        "PID", renderer, "text", 0, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(app->process_list_view), col_pid);
    
    GtkTreeViewColumn *col_user = gtk_tree_view_column_new_with_attributes(
        "User", renderer, "text", 1, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(app->process_list_view), col_user);
    
    GtkTreeViewColumn *col_cpu = gtk_tree_view_column_new_with_attributes(
        "CPU%", renderer, "text", 2, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(app->process_list_view), col_cpu);
    
    GtkTreeViewColumn *col_mem = gtk_tree_view_column_new_with_attributes(
        "MEM%", renderer, "text", 3, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(app->process_list_view), col_mem);
    
    GtkTreeViewColumn *col_cmd = gtk_tree_view_column_new_with_attributes(
        "Command", renderer, "text", 4, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(app->process_list_view), col_cmd);
    gtk_tree_view_column_set_expand(col_cmd, TRUE);
    
    // Add to scrolled window
    GtkWidget *scrolled = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scrolled),
                                  GTK_POLICY_AUTOMATIC, GTK_POLICY_AUTOMATIC);
    gtk_container_add(GTK_CONTAINER(scrolled), app->process_list_view);
    gtk_box_pack_start(GTK_BOX(vbox), scrolled, TRUE, TRUE, 0);
    
    return vbox;
}

/**
 * @brief Initialize the application window
 */
void activate(GtkApplication *gtk_app, gpointer user_data) {
    AppWidgets *app = g_new0(AppWidgets, 1);
    
    // Create main window
    app->window = gtk_application_window_new(gtk_app);
    gtk_window_set_title(GTK_WINDOW(app->window), APP_TITLE);
    gtk_window_set_default_size(GTK_WINDOW(app->window), 800, 600);
    
    // Create notebook with tabs
    app->notebook = gtk_notebook_new();
    
    // Add tabs
    gtk_notebook_append_page(GTK_NOTEBOOK(app->notebook),
                            create_info_tab(app),
                            gtk_label_new("Process Info"));
    
    gtk_notebook_append_page(GTK_NOTEBOOK(app->notebook),
                            create_create_tab(app),
                            gtk_label_new("Create Process"));
    
    gtk_notebook_append_page(GTK_NOTEBOOK(app->notebook),
                            create_edit_tab(app),
                            gtk_label_new("Edit Process"));
    
    gtk_notebook_append_page(GTK_NOTEBOOK(app->notebook),
                            create_list_tab(app),
                            gtk_label_new("Process List"));
    
    gtk_container_add(GTK_CONTAINER(app->window), app->notebook);
    
    // Show all widgets
    gtk_widget_show_all(app->window);
    
    // Store app pointer for cleanup
    g_object_set_data_full(G_OBJECT(app->window), "app-widgets", app, g_free);
}

/**
 * @brief Main entry point
 */
int main(int argc, char *argv[]) {
    GtkApplication *app;
    int status;
    
    app = gtk_application_new("com.processinspector.gui", G_APPLICATION_DEFAULT_FLAGS);
    g_signal_connect(app, "activate", G_CALLBACK(activate), NULL);
    status = g_application_run(G_APPLICATION(app), argc, argv);
    g_object_unref(app);
    
    return status;
}
