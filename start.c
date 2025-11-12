#include <gtk/gtk.h>
#include <cairo.h>

// Draw callback
static gboolean draw_callback(GtkWidget *widget, cairo_t *cr, gpointer data) {
    // Draw a line
    cairo_set_source_rgb(cr, 0, 0, 1); // blue
    cairo_set_line_width(cr, 2);
    cairo_move_to(cr, 10, 10);
    cairo_line_to(cr, 200, 10);
    cairo_stroke(cr);

    // Draw rectangle
    cairo_set_source_rgb(cr, 1, 0, 0); // red
    cairo_rectangle(cr, 10, 20, 200, 100);
    cairo_fill(cr);

    // Draw arc
    cairo_set_source_rgb(cr, 0, 1, 0); // green
    cairo_arc(cr, 300, 110, 100, 315 * G_PI / 180, (315 + 90) * G_PI / 180);
    cairo_fill(cr);

    // Draw polygon
    cairo_set_source_rgb(cr, 1, 0.5, 0); // orange
    double points[5][2] = {{250,150},{250,300},{300,350},{400,300},{320,190}};
    cairo_move_to(cr, points[0][0], points[0][1]);
    for(int i=1; i<5; i++)
        cairo_line_to(cr, points[i][0], points[i][1]);
    cairo_close_path(cr);
    cairo_fill(cr);

    return FALSE;
}

int main(int argc, char *argv[]) {
    gtk_init(&argc, &argv);

    GtkWidget *window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(window), "Drawing Shapes");
    gtk_window_set_default_size(GTK_WINDOW(window), 500, 500);

    g_signal_connect(window, "destroy", G_CALLBACK(gtk_main_quit), NULL);

    // Create a drawing area
    GtkWidget *drawing_area = gtk_drawing_area_new();
    gtk_container_add(GTK_CONTAINER(window), drawing_area);
    g_signal_connect(G_OBJECT(drawing_area), "draw", G_CALLBACK(draw_callback), NULL);

    gtk_widget_show_all(window);
    gtk_main();

    return 0;
}

