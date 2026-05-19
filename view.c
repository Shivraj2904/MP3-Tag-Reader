#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "view.h"

void view(char *filename)
{
    printf("📄 Viewing MP3 tag information...\n\n");

    FILE *fptr = fopen(filename, "rb");
    if (fptr == NULL)
    {
        printf("❌ Error: Unable to open file: %s\n\n", filename);
        return;
    }

    char ID[3];
    fread(ID, 1, 3, fptr);

    if (!strcmp(ID, "ID3"))
    {
        printf("✅ ID3 header found.\n\n");

        fseek(fptr, 3, SEEK_CUR);   // Skip version + flags

        char size[4];
        fread(size, 1, 4, fptr);    // Read total tag size

        int i = 0;

        while (i < 6)
        {
            char newtag[5];
            fread(newtag, 1, 4, fptr);
            newtag[4] = '\0';

            char newsize[4];
            fread(newsize, 1, 4, fptr);

            fseek(fptr, 3, SEEK_CUR);  // Skip flags + extra byte

            unsigned int num = (newsize[0] << 24) |
                               (newsize[1] << 16) |
                               (newsize[2] << 8) |
                                newsize[3];

            char data[num];
            fread(data, 1, num - 1, fptr);
            data[num - 1] = '\0';

            if (!strcmp(newtag, "TIT2"))
                printf("🎵 TITLE      : %s\n", data);
            else if (!strcmp(newtag, "TPE1"))
                printf("🎤 ARTIST     : %s\n", data);
            else if (!strcmp(newtag, "TALB"))
                printf("💿 ALBUM      : %s\n", data);
            else if (!strcmp(newtag, "TYER"))
                printf("📅 YEAR       : %s\n", data);
            else if (!strcmp(newtag, "TCON"))
                printf("📚 CONTENT    : %s\n", data);
            else if (!strcmp(newtag, "COMM"))
                printf("🎼 COMMENT    : %s\n\n", data);
            else
            {
                printf("⚠️  Unknown tag encountered. Stopping view.\n");
                return;
            }

            i++;
        }
    }
    else
    {
        printf("❌ ERROR: The provided file is not a valid MP3 with ID3 tags.\n");
        printf("ℹ️  Please provide a proper MP3 file.\n");
        return;
    }
}
