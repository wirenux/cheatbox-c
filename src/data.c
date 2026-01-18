#include <stdio.h>
#include <dirent.h>
#include <string.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>
#include "../includes/cJSON.h"

#define MAX_FILES 100
#define MAX_PATH 1024

typedef struct {
    char filenames[MAX_FILES][256];
    int count;
} CheatData;

int get_key() {
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    if (ch == 27) { 
        getchar(); // skip '['
        ch = getchar(); 
    }
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

void remove_extension(char* filename) {
    char *dot = strrchr(filename, '.');
    if (dot != NULL) *dot = '\0';
}

int select_domain(CheatData *data) {
    struct dirent *entry;
    DIR *dp = opendir("./data");
    data->count = 0;
    if (!dp) return -1;

    while ((entry = readdir(dp)) != NULL && data->count < MAX_FILES) {
        if (strstr(entry->d_name, ".json") && strcmp(entry->d_name, "ascii.json") != 0) {
            strcpy(data->filenames[data->count++], entry->d_name);
        }
    }
    closedir(dp);

    int selected = 0;
    while (1) {
        system("clear");
        printf("CheatBox> Select the cheatsheet to display\n\n");
        for (int i = 0; i < data->count; i++) {
            char display_name[256];
            strcpy(display_name, data->filenames[i]);
            remove_extension(display_name);
            printf("%s %s\n", (i == selected) ? " *" : "  ", display_name);
        }

        int key = get_key();
        if (key == 'A' && selected > 0) selected--;
        else if (key == 'B' && selected < data->count - 1) selected++;
        else if (key == 10) return selected;
    }

    printf("test");
    // system("clear");
}

cJSON* load_json_file(const char *filename) {
    char path[MAX_PATH];
    snprintf(path, sizeof(path), "./data/%s", filename);

    FILE *f = fopen(path, "rb");
    if (!f) return NULL;

    fseek(f, 0, SEEK_END);
    long len = ftell(f);
    fseek(f, 0, SEEK_SET);

    char *data = malloc(len + 1);
    fread(data, 1, len, f);
    fclose(f);
    data[len] = '\0';

    cJSON *json = cJSON_Parse(data);
    free(data);
    return json;
}