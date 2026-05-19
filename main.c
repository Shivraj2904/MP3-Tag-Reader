#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "view.h"
#include "edit.h"

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        printf("❌ Error: Invalid arguments\n");
        printf("ℹ️  Usage: ./a.out --help\n");
        return 1;
    }
    else if (!strcmp(argv[1], "--help"))
    {
        printf("\n========== 📘 MP3 TAG EDITOR HELP MENU ==========\n");
        printf("Available Options:\n\n");
        printf("  -v <file.mp3>                -->    View MP3 tag information\n");
        printf("  -e <tag> <text> <file.mp3>   -->    Edit specific MP3 tag\n\n");
        printf("Tag Options:\n");
        printf("  -t    --> Edit Title\n");
        printf("  -a    --> Edit Artist\n");
        printf("  -A    --> Edit Album\n");
        printf("  -y    --> Edit Year\n");
        printf("  -m    --> Edit Content Type\n");
        printf("  -c    --> Edit Comment\n");
        printf("=================================================\n\n");
    }
    else if (!strcmp(argv[1], "-v"))
    {
        if (argc == 3)
        {
            view(argv[2]);
        }
        else
        {
            printf("❌ Error: MP3 file missing.\n");
            printf("ℹ️  Usage: ./a.out -v <file.mp3>\n");
        }
    }
    else if (!strcmp(argv[1], "-e"))
    {
        if (argc == 5)
        {
            char *arr_tag[6] = {"-t", "-a", "-A", "-y", "-m", "-c"};
            char *arr_tagdata[6] = {"TIT2", "TPE1", "TALB", "TYER", "TCON", "COMM"};

            int found = 0;

            for (int i = 0; i < 6; i++)
            {
                if (!strcmp(argv[2], arr_tag[i]))
                {
                    found = 1;
                    edit(arr_tagdata[i], argv[3], argv[4]);
                    printf("✅ MP3 tag updated successfully!\n");
                    break;
                }
            }

            if (!found)
            {
                printf("❌ Error: Invalid tag option.\n");
                printf("ℹ️  Use --help to view valid tag options.\n");
            }
        }
        else
        {
            printf("❌ Error: Missing arguments for editing.\n");
            printf("ℹ️  Usage: ./a.out -e <tag> <new_text> <file.mp3>\n");
        }
    }
}
