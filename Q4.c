//Haris Jawaid 25K-3005 BSE-1B
//Question 4

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct Book {
    int id;
    int popularity;
};

void moveToEnd(struct Book books[], int index, int booksCount) {
    struct Book temp = books[index];
    int i;
    for (i = index; i < booksCount - 1; i++) {
        books[i] = books[i + 1];
    }
    books[booksCount - 1] = temp;
}

void add(int id, int popularity, struct Book books[], int capacity, int *booksCount) {

    int i;
    for (i = 0; i < *booksCount; i++) {
        if (books[i].id == id) {
            books[i].popularity = popularity;
            moveToEnd(books, i, *booksCount);
            return;
        }
    }

    if (*booksCount == capacity) {
        for (i = 0; i < *booksCount - 1; i++) {
            books[i] = books[i + 1];
        }
        (*booksCount)--;
    }

    books[*booksCount].id = id;
    books[*booksCount].popularity = popularity;
    (*booksCount)++;
}

int access(int id, struct Book books[], int booksCount) {
    
    int i;
	for (i = 0; i < booksCount; i++) {
        if (books[i].id == id) {
            int pop = books[i].popularity;
            moveToEnd(books, i, booksCount); 
            return pop;
        }
    }
    return -1; 
}

int main() {
    int i,capacity, Q, booksCount = 0;
    printf("Enter capacity and number of operations:\n");
    scanf("%d %d", &capacity, &Q);

    struct Book *books = malloc(sizeof(struct Book) * capacity);
    if (!books) { perror("malloc failed"); return 1; }

    for (i = 0; i < Q; i++) {
        char op[10];
        printf("Enter operation (ADD/ACCESS):\n");
        scanf("%s", op);

        if (strcmp(op, "ADD") == 0) {
            int x, y;
            printf("Enter Book ID and Popularity:\n");
            scanf("%d %d", &x, &y);
            add(x, y, books, capacity, &booksCount);
        }
        else if (strcmp(op, "ACCESS") == 0) {
            int x;
            printf("Enter Book ID to access:\n");
            scanf("%d", &x);
            printf("%d\n", access(x, books, booksCount));
        }
    }
    free(books);
    return 0;
}
