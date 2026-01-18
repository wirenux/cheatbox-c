#include <stdio.h>
#include "../includes/cJSON.h"

// Forward declarations of functions from other files
typedef struct {
    char filenames[100][256];
    int count;
} CheatData;

int select_domain(CheatData *data);
cJSON* load_json_file(const char *filename);
void display_bento(cJSON *json_data);

int main() {
    CheatData appData;
    
    // 1. Interactive Selection (from data.c)
    int index = select_domain(&appData);

    if (index >= 0 && index < appData.count) {
        // 2. Load the JSON (from data.c)
        cJSON *json = load_json_file(appData.filenames[index]);
        
        if (json) {
            // 3. Display the Bento (from display.c)
            display_bento(json);
            cJSON_Delete(json);
        } else {
            printf("Error: Could not parse cheat sheet.\n");
        }
    }

    return 0;
}