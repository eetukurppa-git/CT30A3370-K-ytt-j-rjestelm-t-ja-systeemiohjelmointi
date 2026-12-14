#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

struct node {
    char *line;
    struct node *next;
};

int main(int argc, char *argv[]) {
    FILE *in = stdin;
    FILE *out = stdout;

    if (argc > 3) {
        fprintf(stderr, "usage: reverse <input> <output>\n");
        exit(1);
    }

    if (argc == 3) {
        struct stat s1, s2;
        if (strcmp(argv[1], argv[2]) == 0 ||
            (stat(argv[1], &s1) == 0 && stat(argv[2], &s2) == 0 &&
             s1.st_dev == s2.st_dev && s1.st_ino == s2.st_ino)) {
            fprintf(stderr, "reverse: input and output file must differ\n");
            exit(1);
        }
    }

    if (argc >= 2) {
        in = fopen(argv[1], "r");
        if (in == NULL) {
            fprintf(stderr, "reverse: cannot open file '%s'\n", argv[1]);
            exit(1);
        }
    }

    if (argc == 3) {
        out = fopen(argv[2], "w");
        if (out == NULL) {
            fprintf(stderr, "reverse: cannot open file '%s'\n", argv[2]);
            exit(1);
        }
    }

    struct node *head = NULL;
    char *line = NULL;
    size_t len = 0;

    while (getline(&line, &len, in) != -1) {
        struct node *n = malloc(sizeof(struct node));
        if (n == NULL) {
            fprintf(stderr, "malloc failed\n");
            exit(1);
        }
        n->line = line;
        n->next = head;
        head = n;

        line = NULL;
        len = 0;
    }

    struct node *cur = head;
    while (cur != NULL) {
        fprintf(out, "%s", cur->line);
        cur = cur->next;
    }

    fclose(in);
    fclose(out);
    return 0;
}
