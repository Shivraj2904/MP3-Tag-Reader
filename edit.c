#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "edit.h"

void edit(char *d_tag, char *edit_text, char *filename)
{
    printf("✏️  Editing MP3 tag...\n");

    FILE *fptr = fopen(filename, "rb");
    if (fptr == NULL)
    {
        printf("❌ Error: Unable to open input file: %s\n", filename);
        return;
    }

    FILE *tptr = fopen("tmp.mp3", "wb");
    if (tptr == NULL)
    {
        printf("❌ Error: Unable to create temporary file.\n");
        fclose(fptr);
        return;
    }

    char head[10];
    fread(head, 1, 10, fptr);
    fwrite(head, 1, 10, tptr);

    while (1)
    {
        char tag[5];
        if (fread(tag, 1, 4, fptr) != 4)
        {
            printf("⚠️  Reached end of tags or invalid MP3 structure.\n");
            break;
        }

        tag[4] = '\0';

        unsigned char tagsize[4];
        char flag[2];

        fread(tagsize, 1, 4, fptr);
        unsigned int num = (tagsize[0] << 24) | (tagsize[1] << 16) | (tagsize[2] << 8) | tagsize[3];
        fread(flag, 1, 2, fptr);

        char tag_data[num];
        fread(tag_data, 1, num, fptr);

        if (!strcmp(tag, d_tag))
        {
            printf("🔍 Found tag: %s\n", tag);
            printf("✏️  Updating tag value...\n");

            unsigned int new_size = strlen(edit_text) + 1;
            unsigned char size_arr[4];

            size_arr[0] = (new_size >> 24) & 0xFF;
            size_arr[1] = (new_size >> 16) & 0xFF;
            size_arr[2] = (new_size >> 8) & 0xFF;
            size_arr[3] = new_size & 0xFF;

            fwrite(tag, 1, 4, tptr);
            fwrite(size_arr, 1, 4, tptr);
            fputc(0x00, tptr);
            fwrite(flag, 1, 2, tptr);
            fwrite(edit_text, 1, new_size - 1, tptr);

            printf("✅ Tag updated successfully!\n");
            break;
        }
        else
        {
            fwrite(tag, 1, 4, tptr);
            fwrite(tagsize, 1, 4, tptr);
            fwrite(flag, 1, 2, tptr);
            fwrite(tag_data, 1, num, tptr);
        }
    }

    char ch[1];
    while (fread(ch, 1, 1, fptr))
        fwrite(ch, 1, 1, tptr);

    fclose(fptr);
    fclose(tptr);

    remove(filename);
    rename("tmp.mp3", filename);

    printf("📁 File updated successfully and saved as: %s\n", filename);
}
