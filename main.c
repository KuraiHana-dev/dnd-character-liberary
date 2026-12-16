#include "raylib.h"
#include "cJSON/cJSON.h"
#include <dirent.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/stat.h>
#define MAX_CHARACTERS 100
#define MAX_FILENAME 512

typedef struct {
    char names[MAX_CHARACTERS][MAX_FILENAME];
    int count;
} CharacterList;

CharacterList get_character_names(void)
{
    CharacterList list = {0};

    struct dirent *de;
    struct stat path_stat;
    DIR *dr = opendir(".");

    if (dr == NULL)
    {
        perror("opendir");
        return list;
    }

    while ((de = readdir(dr)) != NULL)
    {
        if (strcmp(de->d_name, ".") == 0 ||
            strcmp(de->d_name, "..") == 0)
            continue;

        if (stat(de->d_name, &path_stat) == 0 &&
            S_ISREG(path_stat.st_mode))
        {
            size_t len = strlen(de->d_name);

            if (len >= 5 &&
                strcmp(de->d_name + len - 5, ".json") == 0)
            {
                if (list.count < MAX_CHARACTERS)
                {
                    snprintf(list.names[list.count],
                             MAX_FILENAME, "%s", de->d_name);

                    list.count++;
                }
            }
        }
    }

    closedir(dr);
    return list;
}
int main(void)
{
    CharacterList characters = get_character_names();

    for (int i = 0; i < characters.count; i++)
    {
        printf("Character %d: %s\n",
               i, characters.names[i]);
    }

    
    InitWindow(640, 480, "charater list");
    SetTargetFPS(60);
    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        int lineheight =20;
        for(int i = 0; i < characters.count; i++){
            DrawText(characters.names[i],lineheight,0 + ((i*lineheight)+2),lineheight,BLACK);
        }
        
        EndDrawing();
    }

    CloseWindow();
    return 0;
}

