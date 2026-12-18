#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_MACROS 100
#define MAX_LEN 200
#define MAX_ARGS 10

struct macro
{
    char name[50];
    char value[MAX_LEN];
    char arg[MAX_ARGS][50];
    int arg_count;
    int function;
};

struct macro m[MAX_MACROS];
int count = 0;

void expand_line(char *line, FILE *op)
{
    char result[2000] = "";
    char token[100], args[MAX_ARGS][100];
    char temp[1000], word[100];
    char *p = line, *q;
    int i, j, k, n, found, len;

    while (*p)
    {
        if (isalpha((unsigned char)*p) || *p == '_')
        {
            i = 0;

            while (isalnum((unsigned char)*p) || *p == '_')
            {
                if (i < 99)
                    token[i++] = *p;
                p++;
            }

            token[i] = '\0';
            found = 0;

            for (j = 0; j < count; j++)
            {
                if (strcmp(token, m[j].name) == 0)
                {
                    if (m[j].function)
                    {
                        q = p;

                        if (*q != '(')
                            continue;

                        q++;
                        n = 0;
                        k = 0;

                        while (*q && *q != ')' && n < m[j].arg_count)
                        {
                            if (*q == ',')
                            {
                                args[n][k] = '\0';
                                n++;
                                k = 0;
                            }
                            else if (k < 99)
                            {
                                args[n][k++] = *q;
                            }

                            q++;
                        }

                        if (*q != ')' || n + 1 != m[j].arg_count)
                            continue;

                        args[n][k] = '\0';
                        temp[0] = '\0';

                        q = m[j].value;

                        while (*q)
                        {
                            if (isalpha((unsigned char)*q) || *q == '_')
                            {
                                i = 0;

                                while (isalnum((unsigned char)*q) || *q == '_')
                                    word[i++] = *q++;

                                word[i] = '\0';

                                for (k = 0; k < m[j].arg_count; k++)
                                {
                                    if (strcmp(word, m[j].arg[k]) == 0)
                                        break;
                                }

                                if (k < m[j].arg_count)
                                    strcat(temp, args[k]);
                                else
                                    strcat(temp, word);
                            }
                            else
                            {
                                len = strlen(temp);
                                temp[len] = *q++;
                                temp[len + 1] = '\0';
                            }
                        }

                        strcat(result, temp);
                        p = q + 1;
                        found = 1;
                        break;
                    }
                    else
                    {
                        strcat(result, m[j].value);
                        found = 1;
                        break;
                    }
                }
            }

            if (!found)
                strcat(result, token);
        }
        else
        {
            len = strlen(result);
            result[len] = *p++;
            result[len + 1] = '\0';
        }
    }

    fprintf(op, "%s", result);
}

void macro_replace(FILE *tp2, FILE *op)
{
    char line[MAX_LEN];
    char *p;
    int i, j;

    count = 0;

    while (fgets(line, sizeof(line), tp2))
    {
        p = line;

        while (isspace((unsigned char)*p))
            p++;

        if (strncmp(p, "#define", 7) == 0 &&
            isspace((unsigned char)p[7]))
        {
            if (count >= MAX_MACROS)
                continue;

            p += 7;

            while (isspace((unsigned char)*p))
                p++;

            i = 0;

            while ((isalnum((unsigned char)*p) || *p == '_') &&
                   i < 49)
            {
                m[count].name[i++] = *p++;
            }

            m[count].name[i] = '\0';
            m[count].arg_count = 0;
            m[count].function = 0;

            if (*p == '(')
            {
                m[count].function = 1;
                p++;

                while (*p && *p != ')')
                {
                    while (isspace((unsigned char)*p))
                        p++;

                    if (*p == ')')
                        break;

                    j = 0;

                    while ((isalnum((unsigned char)*p) || *p == '_') &&
                           j < 49)
                    {
                        m[count].arg[m[count].arg_count][j++] = *p++;
                    }

                    m[count].arg[m[count].arg_count][j] = '\0';

                    if (j > 0 && m[count].arg_count < MAX_ARGS - 1)
                        m[count].arg_count++;

                    while (isspace((unsigned char)*p))
                        p++;

                    if (*p == ',')
                        p++;
                    else
                        break;
                }

                if (*p == ')')
                    p++;
            }

            while (isspace((unsigned char)*p))
                p++;

            strncpy(m[count].value, p, MAX_LEN - 1);
            m[count].value[strcspn(m[count].value, "\n")] = '\0';

            count++;
        }
        else
        {
            expand_line(line, op);
        }
    }
}