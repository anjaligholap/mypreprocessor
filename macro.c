#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "header.h"

#define MAX_MACROS 100
#define MAX_NAME 100
#define MAX_VALUE 400
#define MAX_LINE 500
#define MAX_ARGS 10

void macro(FILE *fp, FILE *fp1)
{
    char line[MAX_LINE];
    char name[MAX_MACROS][MAX_NAME];
    char value[MAX_MACROS][MAX_VALUE];
    char param[MAX_MACROS][MAX_ARGS][MAX_NAME];

    int pcount[MAX_MACROS];
    int isfunc[MAX_MACROS];

    int c = 0, i, j, k, n;

    /* FIRST PASS: Collect macro definitions */

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        char *ptr = line;

        while (*ptr == ' ' || *ptr == '\t')
            ptr++;

        if (strncmp(ptr, "#define", 7) == 0)
        {
            ptr += 7;

            while (*ptr == ' ' || *ptr == '\t')
                ptr++;

            if (c >= MAX_MACROS)
                continue;

            j = 0;

            while ((isalnum((unsigned char)*ptr) ||
                    *ptr == '_') && j < MAX_NAME - 1)
            {
                name[c][j++] = *ptr++;
            }

            name[c][j] = '\0';

            pcount[c] = 0;
            isfunc[c] = 0;

            /* Check function-like macro */

            if (*ptr == '(')
            {
                isfunc[c] = 1;
                ptr++;

                while (*ptr != ')' && *ptr != '\0')
                {
                    while (*ptr == ' ' || *ptr == '\t')
                        ptr++;

                    j = 0;

                    if (pcount[c] >= MAX_ARGS)
                        break;

                    while ((isalnum((unsigned char)*ptr) ||
                            *ptr == '_') && j < MAX_NAME - 1)
                    {
                        param[c][pcount[c]][j++] = *ptr++;
                    }

                    param[c][pcount[c]][j] = '\0';

                    pcount[c]++;

                    while (*ptr == ' ' || *ptr == '\t')
                        ptr++;

                    if (*ptr == ',')
                        ptr++;
                    else
                        break;
                }

                if (*ptr == ')')
                    ptr++;
            }

            while (*ptr == ' ' || *ptr == '\t')
                ptr++;

            j = 0;

            while (*ptr != '\n' && *ptr != '\r' &&
                   *ptr != '\0' && j < MAX_VALUE - 1)
            {
                value[c][j++] = *ptr++;
            }

            value[c][j] = '\0';

            c++;
        }
    }

    /* SECOND PASS: Macro substitution */

    rewind(fp);

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        char *ptr = line;

        while (*ptr == ' ' || *ptr == '\t')
            ptr++;

        if (strncmp(ptr, "#define", 7) == 0)
            continue;

        if (strncmp(ptr, "#include", 8) == 0)
        {
            fputs(line, fp1);
            continue;
        }

        i = 0;

        while (line[i] != '\0')
        {
            if (isalpha((unsigned char)line[i]) ||
                line[i] == '_')
            {
                char word[MAX_NAME];
                char args[MAX_ARGS][MAX_VALUE];

                int found = -1;
                int argc = 0;
                int pos, start, depth;
                int quote = 0;

                j = 0;

                while (isalnum((unsigned char)line[i]) ||
                       line[i] == '_')
                {
                    if (j < MAX_NAME - 1)
                        word[j++] = line[i];

                    i++;
                }

                word[j] = '\0';

                /* Search macro name */

                for (k = 0; k < c; k++)
                {
                    if (strcmp(word, name[k]) == 0)
                    {
                        found = k;
                        break;
                    }
                }

                if (found != -1 && isfunc[found])
                {
                    pos = i;

                    while (line[pos] == ' ' ||
                           line[pos] == '\t')
                        pos++;

                    if (line[pos] == '(')
                    {
                        pos++;
                        start = pos;
                        depth = 0;
                        argc = 0;

                        while (line[pos] != '\0')
                        {
                            if (quote)
                            {
                                if (line[pos] == '\\' &&
                                    line[pos + 1] != '\0')
                                    pos += 2;
                                else
                                {
                                    if (line[pos] == quote)
                                        quote = 0;
                                    pos++;
                                }
                                continue;
                            }

                            if (line[pos] == '"' ||
                                line[pos] == '\'')
                                quote = line[pos];

                            else if (line[pos] == '(')
                                depth++;

                            else if (line[pos] == ')')
                            {
                                if (depth == 0)
                                {
                                    if (argc < MAX_ARGS)
                                    {
                                        int end = pos;

                                        while (start < end &&
                                               (line[start] == ' ' ||
                                                line[start] == '\t'))
                                            start++;

                                        while (end > start &&
                                               (line[end - 1] == ' ' ||
                                                line[end - 1] == '\t'))
                                            end--;

                                        n = 0;

                                        while (start < end &&
                                               n < MAX_VALUE - 1)
                                            args[argc][n++] =
                                                line[start++];

                                        args[argc][n] = '\0';

                                        if (n > 0 || argc > 0)
                                            argc++;
                                    }

                                    pos++;
                                    break;
                                }

                                depth--;
                            }

                            else if (line[pos] == ',' && depth == 0)
                            {
                                if (argc >= MAX_ARGS - 1)
                                    break;

                                n = 0;

                                while (start < pos &&
                                       n < MAX_VALUE - 1)
                                    args[argc][n++] =
                                        line[start++];

                                args[argc][n] = '\0';
                                argc++;
                                start = pos + 1;
                            }

                            pos++;
                        }

                        if (pos > 0 && line[pos - 1] == ')' &&
                            argc == pcount[found])
                        {
                            /* Replace parameters */

                            j = 0;

                            while (value[found][j] != '\0')
                            {
                                if (isalpha((unsigned char)value[found][j]) ||
                                    value[found][j] == '_')
                                {
                                    char temp[MAX_NAME];
                                    int t = 0;
                                    int x;

                                    while (isalnum((unsigned char)value[found][j]) ||
                                           value[found][j] == '_')
                                    {
                                        if (t < MAX_NAME - 1)
                                            temp[t++] = value[found][j];

                                        j++;
                                    }

                                    temp[t] = '\0';

                                    for (x = 0; x < pcount[found]; x++)
                                    {
                                        if (strcmp(temp, param[found][x]) == 0)
                                            break;
                                    }

                                    if (x < pcount[found])
                                        fputs(args[x], fp1);
                                    else
                                        fputs(temp, fp1);
                                }
                                else
                                {
                                    fputc(value[found][j], fp1);
                                    j++;
                                }
                            }

                            i = pos;
                        }
                        else
                        {
                            fputs(word, fp1);
                        }
                    }
                    else
                    {
                        fputs(word, fp1);
                    }
                }
                else if (found != -1)
                {
                    fputs(value[found], fp1);
                }
                else
                {
                    fputs(word, fp1);
                }
            }
            else
            {
                /* Preserve strings and character constants */

                if (line[i] == '"' || line[i] == '\'')
                {
                    char quote = line[i];

                    fputc(line[i++], fp1);

                    while (line[i] != '\0')
                    {
                        fputc(line[i], fp1);

                        if (line[i] == '\\' &&
                            line[i + 1] != '\0')
                        {
                            i++;
                            fputc(line[i], fp1);
                        }
                        else if (line[i] == quote)
                        {
                            i++;
                            break;
                        }

                        i++;
                    }
                }
                else
                {
                    fputc(line[i], fp1);
                    i++;
                }
            }
        }
    }
}
