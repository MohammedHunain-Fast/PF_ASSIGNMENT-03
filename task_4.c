#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

struct BookItem {
    int id;
    int score;
    long accessTime;
};

struct Shelf {
    struct BookItem *books;
    int capacity;
    int currentSize;
    long timestamp;
};

void initializeShelf(struct Shelf *shelf, int cap) {
    shelf->capacity = cap;
    shelf->currentSize = 0;
    shelf->books = (struct BookItem *)malloc(sizeof(struct BookItem) * cap);
    shelf->timestamp = 0;
    if (shelf->books == NULL) {
        perror("Failed to allocate memory for shelf books");
        exit(EXIT_FAILURE);
    }
}

int findBookIndex(struct Shelf *shelf, int bookId) {
    for (int i = 0; i < shelf->currentSize; i++) {
        if (shelf->books[i].id == bookId) {
            return i;
        }
    }
    return -1;
}

void removeLeastAccessed(struct Shelf *shelf) {
    if (shelf->currentSize == 0) return;

    long minAccessTime = shelf->books[0].accessTime;
    int removeIndex = 0;
    for (int i = 1; i < shelf->currentSize; i++) {
        if (shelf->books[i].accessTime < minAccessTime) {
            minAccessTime = shelf->books[i].accessTime;
            removeIndex = i;
        }
    }

    for (int i = removeIndex; i < shelf->currentSize - 1; i++) {
        shelf->books[i] = shelf->books[i+1];
    }
    shelf->currentSize--;
}

void addBookToShelf(struct Shelf *shelf, int id, int score) {
    int existingIndex = findBookIndex(shelf, id);
    if (existingIndex != -1) {
        shelf->books[existingIndex].score = score;
        shelf->books[existingIndex].accessTime = ++shelf->timestamp;
        return;
    }

    if (shelf->currentSize == shelf->capacity) {
        removeLeastAccessed(shelf);
    }

    shelf->books[shelf->currentSize].id = id;
    shelf->books[shelf->currentSize].score = score;
    shelf->books[shelf->currentSize].accessTime = ++shelf->timestamp;
    shelf->currentSize++;
}

int accessBookOnShelf(struct Shelf *shelf, int id) {
    int index = findBookIndex(shelf, id);
    if (index != -1) {
        shelf->books[index].accessTime = ++shelf->timestamp;
        return shelf->books[index].score;
    }
    return -1;
}

int main() {
    int capacity, numOperations;
    printf("Enter shelf capacity and number of operations (e.g., 2 5): ");
    scanf("%d %d", &capacity, &numOperations);

    struct Shelf libraryShelf;
    initializeShelf(&libraryShelf, capacity);

    char operationType[10];
    int id, score;

    for (int i = 0; i < numOperations; i++) {
        scanf("%s", operationType);
        if (strcmp(operationType, "ADD") == 0) {
            scanf("%d %d", &id, &score);
            addBookToShelf(&libraryShelf, id, score);
        } else if (strcmp(operationType, "ACCESS") == 0) {
            scanf("%d", &id);
            int result = accessBookOnShelf(&libraryShelf, id);
            printf("%d\n", result);
        }
    }

    free(libraryShelf.books);
    return 0;
}
