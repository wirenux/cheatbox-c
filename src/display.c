#include <ncurses.h>
#include <stdlib.h>
#include <string.h>
#include "../includes/cJSON.h"

#define PANEL_WIDTH 80
#define CMD_WIDTH 30
#define DESC_WIDTH 45
#define GUTTER 2
#define PAD_WIDTH 250  // Wide pad to accommodate long text

// Color Pair IDs
#define CP_DEFAULT 1
#define CP_PRIMARY 2
#define CP_LOGO 3

void init_styles() {
    start_color();
    use_default_colors();
    init_pair(CP_DEFAULT, COLOR_WHITE, -1);
    init_pair(CP_PRIMARY, COLOR_YELLOW, -1);
    init_pair(CP_LOGO, COLOR_BLUE, -1);
}

void apply_color_from_json(cJSON *json_data) {
    cJSON *style = cJSON_GetObjectItem(json_data, "STYLE");
    if (style) {
        cJSON *primary = cJSON_GetObjectItem(style, "primary_color");
        if (primary && primary->valuestring) {
            if (strcmp(primary->valuestring, "blue") == 0) {
                init_pair(CP_PRIMARY, COLOR_BLUE, -1);
                init_pair(CP_LOGO, COLOR_BLUE, -1);
            } else if (strcmp(primary->valuestring, "yellow") == 0) {
                init_pair(CP_PRIMARY, COLOR_YELLOW, -1);
                init_pair(CP_LOGO, COLOR_YELLOW, -1);
            } else if (strcmp(primary->valuestring, "green") == 0) {
                init_pair(CP_PRIMARY, COLOR_GREEN, -1);
                init_pair(CP_LOGO, COLOR_GREEN, -1);
            } else if (strcmp(primary->valuestring, "red") == 0) {
                init_pair(CP_PRIMARY, COLOR_RED, -1);
                init_pair(CP_LOGO, COLOR_RED, -1);
            } else if (strcmp(primary->valuestring, "magenta") == 0) {
                init_pair(CP_PRIMARY, COLOR_MAGENTA, -1);
                init_pair(CP_LOGO, COLOR_MAGENTA, -1);
            }
        }
    }
}

// Define all color
void wprint_rich(WINDOW *win, const char *src) {
    const char *p = src;
    while (*p) {
        if (strncmp(p, "[bold black]", 12) == 0) { wattron(win, A_BOLD); p += 12; }
        else if (strncmp(p, "[white]", 7) == 0) { wattron(win, COLOR_PAIR(CP_DEFAULT)); p += 7; }
        else if (strncmp(p, "[/white]", 8) == 0) { wattron(win, COLOR_PAIR(CP_DEFAULT)); p += 8; }
        else if (strncmp(p, "[yellow]", 8) == 0) { wattron(win, COLOR_PAIR(CP_PRIMARY)); p += 8; }
        else if (strncmp(p, "[blue]", 6) == 0) { wattron(win, COLOR_PAIR(CP_LOGO)); p += 6; }
        else if (strncmp(p, "[/]", 3) == 0) { wattroff(win, A_BOLD); wattron(win, COLOR_PAIR(CP_DEFAULT)); p += 3; }
        else { waddch(win, *p); p++; }
    }
}

// Draw a box into a specific part of the Pad
void draw_panel_to_pad(WINDOW *pad, int y, int x, const char *category, cJSON *commands, int primary_pair) {
    // Calculate the dynamic height
    int height = 3; // Top border + Header line + Bottom border
    cJSON *item;
    cJSON_ArrayForEach(item, commands) {
        const char *desc = cJSON_GetObjectItem(item, "description")->valuestring;
        int len = strlen(desc);
        // Calculate lines: division plus one if there's a remainder
        int wrapped_lines = (len / DESC_WIDTH) + (len % DESC_WIDTH != 0 ? 1 : 0);
        height += (wrapped_lines > 0) ? wrapped_lines : 1; 
    }

    // Draw the Box Frame
    wattron(pad, COLOR_PAIR(primary_pair));
    // Draw vertical lines
    for(int i = 0; i < height; i++) {
        mvwaddch(pad, y + i, x, ACS_VLINE);
        mvwaddch(pad, y + i, x + PANEL_WIDTH, ACS_VLINE);
    }
    // Draw horizontal lines
    for(int i = 0; i <= PANEL_WIDTH; i++) {
        mvwaddch(pad, y, x + i, ACS_HLINE);
        mvwaddch(pad, y + height - 1, x + i, ACS_HLINE);
    }
    // Corners
    mvwaddch(pad, y, x, ACS_ULCORNER);
    mvwaddch(pad, y, x + PANEL_WIDTH, ACS_URCORNER);
    mvwaddch(pad, y + height - 1, x, ACS_LLCORNER);
    mvwaddch(pad, y + height - 1, x + PANEL_WIDTH, ACS_LRCORNER);
    
    // Category Title
    mvwprintw(pad, y, x + 2, " %s ", category);
    wattroff(pad, COLOR_PAIR(primary_pair));

    // Draw Table Header
    wattron(pad, A_DIM | COLOR_PAIR(CP_DEFAULT));
    mvwprintw(pad, y + 1, x + 2, "%-*s   %s", CMD_WIDTH, "Command", "Description");
    wattroff(pad, A_DIM | COLOR_PAIR(CP_DEFAULT));

    // Draw Commands and Wrapped Descriptions
    int curr_line = y + 2;
    cJSON_ArrayForEach(item, commands) {
        const char *cmd = cJSON_GetObjectItem(item, "command")->valuestring;
        const char *desc = cJSON_GetObjectItem(item, "description")->valuestring;

        // Print the command once (left-aligned in its column)
        wattron(pad, COLOR_PAIR(primary_pair) | A_BOLD);
        mvwprintw(pad, curr_line, x + 2, "%-*s", CMD_WIDTH, cmd);
        wattroff(pad, COLOR_PAIR(primary_pair) | A_BOLD);

        // Loop to wrap the description
        int offset = 0;
        int desc_len = strlen(desc);

        if (desc_len == 0) {
            curr_line++; // Handle empty descriptions
        } else {
            while (offset < desc_len) {
                // Print a chunk of the description
                // Using %.*s lets us specify the max width to print
                mvwprintw(pad, curr_line, x + 2 + CMD_WIDTH + 3, "%.*s", DESC_WIDTH, desc + offset);
                curr_line++;
                offset += DESC_WIDTH;
            }
        }
    }
}

void display_bento(cJSON *json_data) {
    initscr();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE); // Enable arrow keys
    init_styles();
    apply_color_from_json(json_data);

    int primary_pair = CP_PRIMARY;

    // Pre-calculate total height needed for the Pad
    int total_pad_h = 500; // Safe overhead
    WINDOW *my_pad = newpad(total_pad_h, PAD_WIDTH);

    // Draw Header to Pad
    cJSON *logo_obj = cJSON_GetObjectItem(json_data, "LOGO");
    cJSON *title_obj = cJSON_GetObjectItem(json_data, "TITLE");
    cJSON *logo_lines = cJSON_GetObjectItem(cJSON_GetArrayItem(logo_obj, 0), "ascii");
    cJSON *title_lines = cJSON_GetObjectItem(cJSON_GetArrayItem(title_obj, 0), "ascii");

    for (int i = 0; i < cJSON_GetArraySize(logo_lines); i++) {
        wmove(my_pad, i + 1, 2);
        wprint_rich(my_pad, cJSON_GetArrayItem(logo_lines, i)->valuestring);
    }
    wattron(my_pad, COLOR_PAIR(primary_pair) | A_BOLD);
    for (int i = 0; i < cJSON_GetArraySize(title_lines); i++) {
        mvwprintw(my_pad, i + 1, 32, "%s", cJSON_GetArrayItem(title_lines, i)->valuestring);
    }
    wattroff(my_pad, COLOR_PAIR(primary_pair) | A_BOLD);

    // Draw Panels to Pad
    int left_y = 9, right_y = 9;
    int left_x = 2, right_x = PANEL_WIDTH + GUTTER + 2;

    cJSON *cat = json_data->child;
    while (cat) {
        if (strcmp(cat->string, "LOGO") != 0 && strcmp(cat->string, "TITLE") != 0 && strcmp(cat->string, "STYLE") != 0) {
            int h = 3;
            cJSON *it;
            cJSON_ArrayForEach(it, cat) h += (strlen(cJSON_GetObjectItem(it, "description")->valuestring) / DESC_WIDTH) + 1;

            if (left_y <= right_y) {
                draw_panel_to_pad(my_pad, left_y, left_x, cat->string, cat, primary_pair);
                left_y += h + 1;
            } else {
                draw_panel_to_pad(my_pad, right_y, right_x, cat->string, cat, primary_pair);
                right_y += h + 1;
            }
        }
        cat = cat->next;
    }

    int max_y = (left_y > right_y) ? left_y : right_y;
    int scroll_row = 0;
    int scroll_col = 0;
    int max_scroll_col = PAD_WIDTH - COLS;
    if (max_scroll_col < 0) max_scroll_col = 0;

    prefresh(my_pad, scroll_row, scroll_col, 0, 0, LINES - 2, COLS - 1);
    refresh();

    // Interaction Loop with status bar
    while (1) {
        // Clear status line
        attron(A_REVERSE);
        mvprintw(LINES - 1, 0, "Arrow Keys: Scroll | Left/Right: Pan | q/ESC: Quit");
        for (int i = 50; i < COLS; i++) addch(' ');
        attroff(A_REVERSE);

        prefresh(my_pad, scroll_row, scroll_col, 0, 0, LINES - 2, COLS - 1);
        refresh();  // Refresh the main screen to show status bar

        int ch = getch();
        if (ch == KEY_DOWN && scroll_row < max_y - LINES + 2) scroll_row++;
        else if (ch == KEY_UP && scroll_row > 0) scroll_row--;
        else if (ch == KEY_LEFT && scroll_col > 0) scroll_col--;
        else if (ch == KEY_RIGHT && scroll_col < max_scroll_col) scroll_col++;
        else if (ch == 'q' || ch == 27) break; // 'q' or ESC to quit
    }

    delwin(my_pad);
    endwin();
}