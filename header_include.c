#include <stdio.h>
#include <string.h>

void header_include(FILE *tp1, FILE *tp2)
{
    char s[200], header[150], line[200];
    char *p;
    FILE *hp;
    int i;

    while (fgets(s, sizeof(s), tp1))
    {
        p = strstr(s, "#include");

        if (p != NULL)
        {
            p += 8;

            while (*p == ' ' || *p == '\t')
                p++;

            if (*p == '<' || *p == '"')
            {
                char end;

                end = (*p == '<') ? '>' : '"';
                p++;
                i = 0;

                while (*p != end && *p != '\0' && i < 149)
                    header[i++] = *p++;

                header[i] = '\0';

                hp = fopen(header, "r");

                /* Try the MSYS2 include directory */
                if (hp == NULL && end == '>')
                {
                    char path[250];

                    snprintf(path, sizeof(path),
                             "C:/msys64/ucrt64/include/%s", header);

                    hp = fopen(path, "r");
                }

                if (hp == NULL)
                {
                    printf("Header file not found: %s\n", header);
                    continue;
                }

                while (fgets(line, sizeof(line), hp))
                    fputs(line, tp2);

                fclose(hp);
                fputc('\n', tp2);
            }
            else
            {
                fputs(s, tp2);
            }
        }
        else
        {
            fputs(s, tp2);
        }
    }
}