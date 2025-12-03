#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char naam[100];
    char batch[32];
    char type[8];
    char reg[11];
    char dob[11];
    char inter[8];
} studeentt;

studeentt *arr = NULL;
int num = 0;

void loadDatabase(const char *f) {
    FILE *fp = fopen(f, "rb");
    if (!fp) return;
    fseek(fp, 0, SEEK_END);
    long s = ftell(fp);
    rewind(fp);
    num = s / sizeof(studeentt);
    arr = malloc(s);
    fread(arr, sizeof(studeentt), num, fp);
    fclose(fp);
}

void saveDatabase(const char *f) {
    FILE *fp = fopen(f, "wb");
    if (!fp) return;
    fwrite(arr, sizeof(studeentt), num, fp);
    fclose(fp);
}

int exist(int x) {
    for (int i = 0; i < num; i++)
        if (arr[i].id == x) return 1;
    return 0;
}

void addStudent(studeentt s, const char *f) {
    if (exist(s.id)) return;
    arr = realloc(arr, (num + 1) * sizeof(studeentt));
    arr[num] = s;
    num++;
    saveDatabase(f);
}

void updateStudent(int x) {
    for (int i = 0; i < num; i++) {
        if (arr[i].id == x) {
            printf("New batch: ");
            scanf("%s", arr[i].batch);
            printf("New type: ");
            scanf("%s", arr[i].type);
            return;
        }
    }
}

void deleteStudent(int x, const char *f) {
    int p = -1;
    for (int i = 0; i < num; i++)
        if (arr[i].id == x) p = i;

    if (p == -1) return;

    for (int i = p; i < num - 1; i++)
        arr[i] = arr[i + 1];

    num--;
    arr = realloc(arr, num * sizeof(studeentt));
    saveDatabase(f);
}

void showAll() {
    if (num == 0) {
        printf("No records.\n");
        return;
    }
    for (int i = 0; i < num; i++) {
        printf("ID: %d\nName: %s\nBatch: %s\nType: %s\nReg: %s\nDOB: %s\nInterest: %s\n\n",
            arr[i].id, arr[i].naam, arr[i].batch, arr[i].type,
            arr[i].reg, arr[i].dob, arr[i].inter);
    }
}

void showBatch() {
    char b[32];
    printf("Enter batch: ");
    scanf("%s", b);
    for (int i = 0; i < num; i++) {
        if (strcmp(arr[i].batch, b) == 0)
            printf("%d - %s - %s\n", arr[i].id, arr[i].naam, arr[i].type);
    }
}

int main() {
    char f[] = "members.dat";
    loadDatabase(f);

    int ch;
    while (1) {
        printf("\n1. Add\n2. Update\n3. Delete\n4. View All\n5. Batch Report\n6. Exit\nEnter: ");
        scanf("%d", &ch);

        if (ch == 1) {
            studeentt s;
            printf("ID: ");
            scanf("%d", &s.id);
            if (exist(s.id)) {
                printf("ID exists\n");
                continue;
            }
            printf("Name: ");
            scanf(" %[^\n]", s.naam);
            printf("Batch: ");
            scanf("%s", s.batch);
            printf("Type (IEEE/ACM): ");
            scanf("%s", s.type);
            printf("Reg date: ");
            scanf("%s", s.reg);
            printf("DOB: ");
            scanf("%s", s.dob);
            printf("Interest: ");
            scanf("%s", s.inter);
            addStudent(s, f);
        }

        else if (ch == 2) {
            int x;
            printf("Enter ID: ");
            scanf("%d", &x);
            updateStudent(x);
            saveDatabase(f);
        }

        else if (ch == 3) {
            int x;
            printf("Enter ID: ");
            scanf("%d", &x);
            deleteStudent(x, f);
        }

        else if (ch == 4) {
            showAll();
        }

        else if (ch == 5) {
            showBatch();
        }

        else if (ch == 6) {
            saveDatabase(f);
            break;
        }
    }

    free(arr);
    return 0;
}

