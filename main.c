#include <stdio.h>
#include <string.h>
#include "header.h"

int main(int argc, char **argv)
{
    FILE *ip, *tp1, *tp2, *op;
    char output[100];

    if (argc != 2)
    {
        printf("Usage: mypreprocessor filename.c\n");
        return 1;
    }

    ip = fopen(argv[1], "r");

    if (ip == NULL)
    {
        printf("Unable to open input file!\n");
        return 1;
    }

    strcpy(output, argv[1]);

    char *p = strrchr(output, '.');

    if (p != NULL)
        strcpy(p, ".i");
    else
        strcat(output, ".i");

    tp1 = fopen("temp1.txt", "w");

    if (tp1 == NULL)
    {
        fclose(ip);
        return 1;
    }

    remove_comments(ip, tp1);
    fclose(ip);
    fclose(tp1);

    tp1 = fopen("temp1.txt", "r");
    tp2 = fopen("temp2.txt", "w");

    if (tp1 == NULL || tp2 == NULL)
        return 1;

    header_include(tp1, tp2);
    fclose(tp1);
    fclose(tp2);

    tp2 = fopen("temp2.txt", "r");
    op = fopen(output, "w");

    if (tp2 == NULL || op == NULL)
        return 1;

    macro_replace(tp2, op);

    fclose(tp2);
    fclose(op);

    remove("temp1.txt");
    remove("temp2.txt");

    printf("Preprocessing completed successfully!\n");
    printf("Output file: %s\n", output);

    return 0;
}

