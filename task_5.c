#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INITIAL_CAPACITY 2

typedef struct {
    char **lines;
    int count;
    int capacity;
} TextEditor;

void initializeEditor(TextEditor *editor) {
    editor->lines = (char **)malloc(sizeof(char *) * INITIAL_CAPACITY);
    if (editor->lines == NULL) {
        perror("Initial memory allocation failed");
        exit(EXIT_FAILURE);
    }
    editor->count = 0;
    editor->capacity = INITIAL_CAPACITY;
}

void expandCapacity(TextEditor *editor) {
    editor->capacity *= 2;
    editor->lines = (char **)realloc(editor->lines, sizeof(char *) * editor->capacity);
    if (editor->lines == NULL) {
        perror("Memory reallocation failed during expansion");
        exit(EXIT_FAILURE);
    }
}

void shrinkToFit(TextEditor *editor) {
    if (editor->count == editor->capacity) return;
    editor->capacity = editor->count;
    editor->lines = (char **)realloc(editor->lines, sizeof(char *) * editor->capacity);
    if (editor->lines == NULL && editor->count > 0) {
        perror("Memory reallocation failed during shrink-to-fit");
        exit(EXIT_FAILURE);
    }
}

void insertLine(TextEditor *editor, int index, const char *text) {
    if (index < 0 || index > editor->count) {
        fprintf(stderr, "Error: Invalid index for insertion.\n");
        return;
    }

    if (editor->count == editor->capacity) {
        expandCapacity(editor);
    }

    memmove(&editor->lines[index + 1], &editor->lines[index], (editor->count - index) * sizeof(char *));

    editor->lines[index] = (char *)malloc(strlen(text) + 1);
    if (editor->lines[index] == NULL) {
        perror("Memory allocation for new line failed");
        exit(EXIT_FAILURE);
    }
    strcpy(editor->lines[index], text);
    editor->count++;
}

void deleteLine(TextEditor *editor, int index) {
    if (index < 0 || index >= editor->count) {
        fprintf(stderr, "Error: Invalid index for deletion.\n");
        return;
    }

    free(editor->lines[index]);
    memmove(&editor->lines[index], &editor->lines[index + 1], (editor->count - index - 1) * sizeof(char *));
    editor->count--;

    if (editor->count > 0 && editor->count < editor->capacity / 2 && editor->capacity > INITIAL_CAPACITY) {
        shrinkToFit(editor);
    }
}

void printAllLines(const TextEditor *editor) {
    printf("\n--- Editor Content ---\n");
    if (editor->count == 0) {
        printf("(Buffer is empty)\n");
        return;
    }
    for (int i = 0; i < editor->count; i++) {
        printf("%03d: %s\n", i + 1, editor->lines[i]);
    }
    printf("----------------------\n");
}

void freeAll(TextEditor *editor) {
    for (int i = 0; i < editor->count; i++) {
        free(editor->lines[i]);
    }
    free(editor->lines);
    editor->lines = NULL;
    editor->count = 0;
    editor->capacity = 0;
}

void saveToFile(const TextEditor *editor, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        perror("Failed to open file for saving");
        return;
    }
    for (int i = 0; i < editor->count; i++) {
        fprintf(file, "%s\n", editor->lines[i]);
    }
    fclose(file);
    printf("Content saved to %s\n", filename);
}

void loadFromFile(TextEditor *editor, const char *filename) {
    freeAll(editor);
    initializeEditor(editor);

    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Failed to open file for loading");
        return;
    }

    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        buffer[strcspn(buffer, "\n")] = 0;
        insertLine(editor, editor->count, buffer);
    }
    fclose(file);
    printf("Content loaded from %s\n", filename);
}


int main() {
    TextEditor editor;
    initializeEditor(&editor);

    insertLine(&editor, 0, "First line of text.");
    insertLine(&editor, 1, "Second line here.");
    insertLine(&editor, 0, "A new beginning.");
    insertLine(&editor, 3, "The very end.");
    printAllLines(&editor);

    deleteLine(&editor, 1);
    printAllLines(&editor);

    insertLine(&editor, 1, "Inserted after deletion.");
    printAllLines(&editor);

    saveToFile(&editor, "editor_output.txt");

    TextEditor loadedEditor;
    loadFromFile(&loadedEditor, "editor_output.txt");
    printAllLines(&loadedEditor);

    freeAll(&editor);
    freeAll(&loadedEditor);

    return 0;
}
