#include <stdio.h>
#include <stdlib.h>
#include "cJSON.h"

int main(void)
{

    FILE *fp = fopen("velvet-verso.json", "rb");

    if (fp == NULL)
    {
        printf("Error: Unable to open the file.\n");
        return 1;
    }

    fseek(fp, 0, SEEK_END);
    long file_size = ftell(fp);
    rewind(fp);

    if (file_size < 0)
    {
        printf("Error: Unable to determine file size.\n");
        fclose(fp);
        return 1;
    }

    char *buffer = malloc((size_t)file_size + 1);

    if (buffer == NULL)
    {
        printf("Error: Memory allocation failed.\n");
        fclose(fp);
        return 1;
    }

    size_t bytes_read = fread(buffer, 1, (size_t)file_size, fp);

    fclose(fp);

    if (bytes_read != (size_t)file_size)
    {
        printf("Error: Failed to read the entire file.\n");
        free(buffer);
        return 1;
    }

    buffer[bytes_read] = '\0';

    cJSON *json = cJSON_Parse(buffer);

    if (json == NULL)
    {
        const char *error_ptr = cJSON_GetErrorPtr();

        if (error_ptr != NULL)
        {
            printf("JSON parsing failed near: %.30s\n", error_ptr);
        }
        else
        {
            printf("Unknown JSON parsing error.\n");
        }

        free(buffer);
        return 1;
    }
    cJSON *character = cJSON_GetObjectItemCaseSensitive(json, "character");

    if (cJSON_IsObject(character))
    {

        cJSON *name = cJSON_GetObjectItemCaseSensitive(character, "name");

        if (cJSON_IsString(name) && name->valuestring != NULL)
        {
            printf("Name : %s\n", name->valuestring);
        }
        cJSON *classes = cJSON_GetObjectItemCaseSensitive(character, "classes");
        if (cJSON_IsArray(classes))
        {
            cJSON *firstclass = cJSON_GetArrayItem(classes, 0);
            if (cJSON_IsObject(firstclass))
            {
                cJSON *classname = cJSON_GetObjectItemCaseSensitive(firstclass,"classId");
                if (cJSON_IsString(classname))
                {
                   printf("ClassName: %s\n", classname->valuestring);
                }
                cJSON *level = cJSON_GetObjectItemCaseSensitive(firstclass,"level");
                if (cJSON_IsNumber(level))
                {
                    printf("    Level: %d\n", level ->valueint);
                }
            }
        }
    }

    cJSON_Delete(json);
    free(buffer);

    return 0;
}
