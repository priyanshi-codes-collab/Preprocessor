#include <stdio.h>

void remove_comments(FILE *ip, FILE *tp1)
{
    int c, ch;
    int quote = 0, escape = 0;
    int prev;

    while ((c = fgetc(ip)) != EOF)
    {
        /* Handle string and character literals */
        if (quote != 0)
        {
            fputc(c, tp1);

            if (escape)
                escape = 0;
            else if (c == '\\')
                escape = 1;
            else if (c == quote)
                quote = 0;

            continue;
        }

        if (c == '"' || c == '\'')
        {
            quote = c;
            fputc(c, tp1);
        }
        else if (c == '/')
        {
            ch = fgetc(ip);

            if (ch == '/')
            {
                while ((c = fgetc(ip)) != '\n' && c != EOF);

                if (c == '\n')
                    fputc('\n', tp1);
            }
            else if (ch == '*')
            {
                prev = 0;

                while ((c = fgetc(ip)) != EOF)
                {
                    if (c == '\n')
                        fputc('\n', tp1);

                    if (prev == '*' && c == '/')
                        break;

                    prev = c;
                }
            }
            else
            {
                fputc('/', tp1);

                if (ch != EOF)
                    ungetc(ch, ip);
            }
        }
        else
        {
            fputc(c, tp1);
        }
    }
}