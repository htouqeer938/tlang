#include <stdio.h>
#include <stdlib.h>

#include "lexer.h"

static char *read_entire_file(const char *path, size_t *out_len)
{
    FILE *f = fopen(path, "rb");
    if (!f)
        return NULL;

    if (fseek(f, 0, SEEK_END) != 0)
    {
        fclose(f);
        return NULL;
    }
    long n = ftell(f);
    if (n < 0)
    {
        fclose(f);
        return NULL;
    }
    rewind(f);

    char *buf = (char *)malloc((size_t)n + 1);
    if (!buf)
    {
        fclose(f);
        return NULL;
    }

    size_t got = fread(buf, 1, (size_t)n, f);
    fclose(f);

    buf[got] = '\0';
    if (out_len)
        *out_len = got;
    return buf;
}

int main(int argc, char **argv)
{
    printf("tlang compiler v0.1\n");

    if (argc < 2)
    {
        printf("usage: tlang <source-file>\n");
        return 1;
    }

    size_t len = 0;
    char *src = read_entire_file(argv[1], &len);
    if (!src)
    {
        fprintf(stderr, "error: cannot read file: %s\n", argv[1]);
        return 1;
    }

    Lexer lx;
    lexer_init(&lx, src, len);

    for (;;)
    {
        Token t = lexer_next(&lx);
        printf("%d:%d  %-8s  ", t.line, t.col, token_kind_name(t.kind));
        if (t.kind == TOK_INT_LIT)
        {
            printf("%ld\n", t.int_value);
        }
        else
        {
            printf("%.*s\n", (int)t.len, t.start);
        }
        if (t.kind == TOK_EOF)
            break;
    }

    free(src);
    return 0;
}
