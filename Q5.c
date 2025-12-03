//Haris Jawaid 25K-3005 BSE-1B
//Question 5

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const int INIT_CAP = 4;
static const int MAX_LEN = 2048;

static void fail(const char *m) {
    perror(m);
    exit(1);
}

static void grow(char ***arr, int *cap, int need) {
    int c = *cap;
    if (c >= need) return;

    if (c == 0) c = INIT_CAP;
    while (c < need) c *= 2;

    char **t = realloc(*arr, sizeof(char*) * c);
    if (!t) fail("realloc");
    *arr = t;
    *cap = c;
}

void shrink(char ***arr, int *cap, int n) {
    char **t;
    if (n == 0) {
        free(*arr);
        *arr = NULL;
        *cap = 0;
        return;
    }
    t = realloc(*arr, sizeof(char*) * n);
    if (!t) return;
    *arr = t;
    *cap = n;
}

void addLine(char ***arr, int *n, int *cap, int idx, const char *txt) {
    if (idx < 0) idx = 0;
    if (idx > *n) idx = *n;

    grow(arr, cap, *n + 1);

    if (idx < *n) {
        memmove(&(*arr)[idx + 1], &(*arr)[idx], (*n - idx) * sizeof(char*));
    }

    int len = strlen(txt);
    char *cpy = malloc(len + 1);
    if (!cpy) fail("malloc");
    memcpy(cpy, txt, len + 1);

    (*arr)[idx] = cpy;
    (*n)++;
}

void delLine(char ***arr, int *n, int *cap, int idx) {
    char **t;
    if (idx < 0 || idx >= *n) {
        printf("Invalid index %d. Range 1..%d\n", idx + 1, *n);
        return;
    }

    free((*arr)[idx]);

    if (idx < *n - 1) {
        memmove(&(*arr)[idx], &(*arr)[idx + 1], (*n - idx - 1) * sizeof(char*));
    }

    (*n)--;

    if (*cap > INIT_CAP && *n <= (*cap / 4)) {
        int newCap = *cap / 2;
        if (newCap < INIT_CAP) newCap = INIT_CAP;
        t = realloc(*arr, sizeof(char*) * newCap);
        if (t) {
            *arr = t;
            *cap = newCap;
        }
    }
}

void printLines(char **arr, int n) {
    int i;
    if (n == 0) {
        printf("[Buffer is empty]\n");
        return;
    }
    for (i = 0; i < n; i++) {
        printf("%d: %s\n", i + 1, arr[i]);
    }
}

void freeAllMem(char ***arr, int *n, int *cap) {
    int i;
    if (*arr) {
        for (i = 0; i < *n; i++) {
            free((*arr)[i]);
        }
        free(*arr);
    }
    *arr = NULL;
    *n = 0;
    *cap = 0;
}

int saveFile(char **arr, int n, const char *name) {
    int i;
    FILE *fp = fopen(name, "w");
    if (!fp) { perror("open"); return -1; }

    for (i = 0; i < n; i++) {
        fprintf(fp, "%s\n", arr[i]);
    }

    fclose(fp);
    return 0;
}

int loadFile(char ***arr, int *n, int *cap, const char *name) {
    FILE *fp = fopen(name, "r");
    char buf[MAX_LEN];
    if (!fp) return 0;

    freeAllMem(arr, n, cap);

    while (fgets(buf, sizeof(buf), fp)) {
        buf[strcspn(buf, "\n")] = 0;
        addLine(arr, n, cap, *n, buf);
    }

    fclose(fp);
    return 0;
}

int main() {
    char **arr = NULL;
    int n = 0, cap = 0;
    char buf[MAX_LEN];
    int ch, pos;

    loadFile(&arr, &n, &cap, "Buffer.txt");
    if (n > 0) printf("Loaded %d lines from Buffer.txt\n", n);

    while (1) {
        printf("\n--- Minimal Line Editor ---\n");
        printf("1) Add line at end\n2) Insert line\n3) Delete line\n");
        printf("4) Print lines\n5) Save file\n6) Shrink\n7) Clear\n8) Exit\n");
        printf("Enter choice: ");

        if (!fgets(buf, sizeof(buf), stdin)) break;
        ch = atoi(buf);

        if (ch == 1) {
            printf("Enter line text: ");
            if (!fgets(buf, sizeof(buf), stdin)) continue;
            buf[strcspn(buf, "\n")] = 0;
            addLine(&arr, &n, &cap, n, buf);
        }
        else if (ch == 2) {
            printf("Enter position: ");
            if (!fgets(buf, sizeof(buf), stdin)) continue;
            pos = atoi(buf);
            if (pos < 1) pos = 1;

            printf("Enter line text: ");
            if (!fgets(buf, sizeof(buf), stdin)) continue;
            buf[strcspn(buf, "\n")] = 0;

            addLine(&arr, &n, &cap, pos - 1, buf);
        }
        else if (ch == 3) {
            printf("Enter position to delete: ");
            if (!fgets(buf, sizeof(buf), stdin)) continue;
            pos = atoi(buf);
            delLine(&arr, &n, &cap, pos - 1);
        }
        else if (ch == 4) {
            printLines(arr, n);
        }
        else if (ch == 5) {
            saveFile(arr, n, "Buffer.txt");
            printf("Saved %d lines.\n", n);
        }
        else if (ch == 6) {
            shrink(&arr, &cap, n);
            printf("Shrink done. Capacity=%d\n", cap);
        }
        else if (ch == 7) {
            freeAllMem(&arr, &n, &cap);
            printf("Cleared.\n");
        }
        else if (ch == 8) {
            break;
        }
        else {
            printf("Invalid choice.\n");
        }
    }

    saveFile(arr, n, "Buffer.txt");
    freeAllMem(&arr, &n, &cap);
    printf("Exiting.\n");
    return 0;
}

