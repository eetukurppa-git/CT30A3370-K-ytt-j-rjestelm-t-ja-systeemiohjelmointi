#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    char buffer[256];
    FILE *fp;
    int i;

    for (i = 1; i < argc; i++) {
        fp = fopen(argv[i], "r");
        if (fp == NULL) {
            printf("my-cat: cannot open file\n");
            exit(1);
        }
        while (fgets(buffer, 256, fp) != NULL) {
            printf("%s", buffer);
        }
        fclose(fp);
    }
    return 0;
}
