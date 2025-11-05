#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NOTES 100
#define MAX_TITLE 50
#define MAX_CONTENT 500
#define STACK_SIZE 100

//--------------------------- STRUCT FOR NOTE ---------------------------
typedef struct {
    char title[MAX_TITLE];
    char content[MAX_CONTENT];
    char dateTime[50];
    char undoStack[STACK_SIZE][MAX_CONTENT];
    int undoTop;
    char redoStack[STACK_SIZE][MAX_CONTENT];
    int redoTop;
} Note;

//--------------------------- GLOBAL DATA -------------------------------
Note notes[MAX_NOTES];
int noteCount = 0;

//--------------------------- UTILITY FUNCTIONS ------------------------
void getTimeStr(char* buffer) {
    time_t now = time(NULL);
    struct tm* t = localtime(&now);
    strftime(buffer, 50, "%Y-%m-%d %H:%M:%S", t);
}

void toLowerStr(char* str) {
    for (int i = 0; str[i]; i++) {
        if (str[i] >= 'A' && str[i] <= 'Z') str[i] += 'a';
    }
}

void removeNewline(char* str) {
    str[strcspn(str, "\n")] = 0;
}

//--------------------------- ADD NOTE ----------------------------------
void addNote() {
    if (noteCount >= MAX_NOTES) {
        printf("Note limit reached!\n");
        return;
    }
    getchar(); // clear newline
    printf("Enter title: ");
    fgets(notes[noteCount].title, MAX_TITLE, stdin);
    removeNewline(notes[noteCount].title);

    printf("Enter content: ");
    fgets(notes[noteCount].content, MAX_CONTENT, stdin);
    removeNewline(notes[noteCount].content);

    getTimeStr(notes[noteCount].dateTime);

    // Initialize undo/redo stacks
    notes[noteCount].undoTop = -1;
    notes[noteCount].redoTop = -1;

    noteCount++;
    printf("Note added!\n");
}

//--------------------------- VIEW NOTES --------------------------------
void viewNotes() {
    if (noteCount == 0) {
        printf("No notes available.\n");
        return;
    }
    printf("\n--- All Notes ---\n");
    for (int i = 0; i < noteCount; i++) {
        printf("\n%d. Title: %s\n   Content: %s\n   Date: %s\n",
               i + 1, notes[i].title, notes[i].content, notes[i].dateTime);
    }
}

//--------------------------- SEARCH NOTE -------------------------------
void searchNote() {
    if (noteCount == 0) {
        printf("No notes available.\n");
        return;
    }

    getchar(); // clear newline
    char input[MAX_CONTENT];
    printf("Enter note number or keyword to search: ");
    fgets(input, MAX_CONTENT, stdin);
    removeNewline(input);

    // Reset found flag for this search
    int found = 0;

    // Check if input is a number
    int num = atoi(input);
    if (num >= 1 && num <= noteCount) {
        printf("\n%d. Title: %s\n   Content: %s\n   Date: %s\n",
               num, notes[num - 1].title, notes[num - 1].content, notes[num - 1].dateTime);
        return;
    }

    char keyword[MAX_CONTENT];
    strcpy(keyword, input);
    toLowerStr(keyword);

    for (int i = 0; i < noteCount; i++) {
        char titleLower[MAX_TITLE], contentLower[MAX_CONTENT];
        strcpy(titleLower, notes[i].title);
        strcpy(contentLower, notes[i].content);
        toLowerStr(titleLower);
        toLowerStr(contentLower);

        if (strstr(titleLower, keyword) || strstr(contentLower, keyword)) {
            printf("\n%d. Title: %s\n   Content: %s\n   Date: %s\n",
                   i + 1, notes[i].title, notes[i].content, notes[i].dateTime);
            found = 1;
        }
    }

    if (!found) {
        printf("No matching notes found.\n");
    }
}

//--------------------------- EDIT NOTE ---------------------------------
void editNote() {
    if (noteCount == 0) {
        printf("No notes available.\n");
        return;
    }
    viewNotes();
    int num;
    printf("Enter note number to edit: ");
    scanf("%d", &num);
    if (num < 1 || num > noteCount) {
        printf("Invalid note number!\n");
        return;
    }
    Note *n = &notes[num - 1];

    getchar(); // clear newline
    printf("Edit title? (y/n): ");
    char ch = getchar();
    getchar();
    if (ch == 'y' || ch == 'Y') {
        printf("Enter new title: ");
        fgets(n->title, MAX_TITLE, stdin);
        removeNewline(n->title);
    }

    printf("Edit content? (y/n): ");
    ch = getchar();
    getchar();
    if (ch == 'y' || ch == 'Y') {
        if (n->undoTop < STACK_SIZE - 1) {
            strcpy(n->undoStack[++n->undoTop], n->content);
        }
        n->redoTop = -1;

        printf("Enter new content: ");
        fgets(n->content, MAX_CONTENT, stdin);
        removeNewline(n->content);
        getTimeStr(n->dateTime);
        printf("Note updated!\n");
    }
}

//--------------------------- DELETE NOTE -------------------------------
void deleteNote() {
    if (noteCount == 0) {
        printf("No notes available.\n");
        return;
    }
    viewNotes();
    int num;
    printf("Enter note number to delete: ");
    scanf("%d", &num);
    if (num < 1 || num > noteCount) {
        printf("Invalid note number!\n");
        return;
    }
    for (int i = num - 1; i < noteCount - 1; i++) {
        notes[i] = notes[i + 1];
    }
    noteCount--;
    printf("Note deleted!\n");
}

//--------------------------- UNDO --------------------------------------
void undoLastEdit() {
    if (noteCount == 0) {
        printf("No notes available.\n");
        return;
    }
    viewNotes();
    int num;
    printf("Enter note number to undo: ");
    scanf("%d", &num);
    if (num < 1 || num > noteCount) {
        printf("Invalid note number!\n");
        return;
    }
    Note *n = &notes[num - 1];
    if (n->undoTop < 0) {
        printf("Nothing to undo for this note!\n");
        return;
    }
    strcpy(n->redoStack[++n->redoTop], n->content);
    strcpy(n->content, n->undoStack[n->undoTop--]);
    printf("Undo done!\n");
}

//--------------------------- REDO --------------------------------------
void redoLastEdit() {
    if (noteCount == 0) {
        printf("No notes available.\n");
        return;
    }
    viewNotes();
    int num;
    printf("Enter note number to redo: ");
    scanf("%d", &num);
    if (num < 1 || num > noteCount) {
        printf("Invalid note number!\n");
        return;
    }
    Note *n = &notes[num - 1];
    if (n->redoTop < 0) {
        printf("Nothing to redo for this note!\n");
        return;
    }
    strcpy(n->undoStack[++n->undoTop], n->content);
    strcpy(n->content, n->redoStack[n->redoTop--]);
    printf("Redo done!\n");
}

//--------------------------- SAVE NOTES --------------------------------
void saveToFile() {
    FILE* fout = fopen("notes.txt", "w");
    if (!fout) return;
    for (int i = 0; i < noteCount; i++) {
        fprintf(fout, "%s|%s|%s\n", notes[i].title, notes[i].content, notes[i].dateTime);
    }
    fclose(fout);
}

//--------------------------- MAIN MENU ---------------------------------
int main() {
    // Start fresh: don't load previous notes
    // loadFromFile();

    int choice;
    do {
        printf("\n==== DIGITAL DIARY ====\n");
        printf("1. Add Note\n");
        printf("2. View All Notes\n");
        printf("3. Search Note\n");
        printf("4. Edit Note\n");
        printf("5. Delete Note\n");
        printf("6. Undo\n");
        printf("7. Redo\n");
        printf("8. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addNote(); break;
            case 2: viewNotes(); break;
            case 3: searchNote(); break;
            case 4: editNote(); break;
            case 5: deleteNote(); break;
            case 6: undoLastEdit(); break;
            case 7: redoLastEdit(); break;
            case 8: saveToFile(); printf("Notes saved. Exiting...\n"); break;
            default: printf("Invalid choice!\n");
        }
    } while (choice != 8);

    return 0;
}
