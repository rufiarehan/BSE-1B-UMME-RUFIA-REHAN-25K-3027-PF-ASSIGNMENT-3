#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void printAllLines(char **lines, int count) {
    if(count == 0) {
        printf("Buffer is empty.\n");
        return;
    }
    printf("\n--- Current Text ---\n");
    int i;
    for(i=0; i<count; i++) {
        printf("%d: %s", i+1, lines[i]); 
    }
    printf("-------------------\n");
}

void insertLine(char ***linesPtr, int *count, int *capacity, int index, char *text) {
    if(*count >= *capacity) {
        *capacity *= 2;
        char **temp = realloc(*linesPtr, (*capacity)*sizeof(char*));
        if(temp == NULL) {
            printf("Error: Memory allocation failed!\n");
            return;
        }
        *linesPtr = temp;
    }
    if(index < 0) index = 0;
    if(index > *count) index = *count;

  
    int i;
    for(i = *count; i > index; i--) {
        (*linesPtr)[i] = (*linesPtr)[i-1];
    }

   
    (*linesPtr)[index] = malloc(strlen(text)+1);
    if((*linesPtr)[index] == NULL) {
        printf("Error: Memory allocation failed!\n");
        return;
    }
    strcpy((*linesPtr)[index], text);
    (*count)++;
}

void deleteLine(char **lines, int *count, int index) {
    if(index < 0 || index >= *count) {
        printf("Invalid index!\n");
        return;
    }
    free(lines[index]);
    int i;
    for(i=index; i<*count-1; i++) {
        lines[i] = lines[i+1];
    }
    (*count)--;
}


void freeAll(char **lines, int count) {
	int i;
    for(i=0; i<count; i++) {
        free(lines[i]);
    }
    free(lines);
}

void shrinkToFit(char ***linesPtr, int count, int *capacity) {
    char **temp = realloc(*linesPtr, count * sizeof(char*));
    if(temp != NULL) {
        *linesPtr = temp;
        *capacity = count;
        printf("Buffer shrunk to fit %d lines.\n", count);
    }
}


void saveToFile(char **lines, int count, char *filename) {
    FILE *fp = fopen(filename, "w");
    if(fp == NULL) {
        printf("Error: Cannot open file for writing!\n");
        return;
    }
    int i;
    for(i=0; i<count; i++) {
        fputs(lines[i], fp);
    }
    fclose(fp);
    printf("Buffer saved to %s\n", filename);
}

void loadFromFile(char ***linesPtr, int *count, int *capacity, char *filename) {
    FILE *fp = fopen(filename, "r");
    if(fp == NULL) {
        printf("Error: Cannot open file for reading!\n");
        return;
    }
    char buffer[1000];
    while(fgets(buffer, sizeof(buffer), fp)) {
        insertLine(linesPtr, count, capacity, *count, buffer);
    }
    fclose(fp);
    printf("File %s loaded successfully.\n", filename);
}

int main() {
    int capacity = 5, count = 0;
    char **lines = malloc(capacity * sizeof(char*));
    if(lines == NULL) {
        printf("Error: Memory allocation failed!\n");
        return 1;
    }

    int choice, index;
    char buffer[1000], filename[100];

    while(1) {
        printf("\n--- Minimal Text Editor ---\n");
        printf("1. Insert Line\n");
        printf("2. Delete Line\n");
        printf("3. Print All Lines\n");
        printf("4. Shrink Buffer\n");
        printf("5. Save to File\n");
        printf("6. Load from File\n");
        printf("7. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        getchar(); // consume newline

        switch(choice) {
            case 1:
                printf("Enter line index to insert: ");
                scanf("%d", &index);
                getchar(); // consume newline
                printf("Enter text: ");
                fgets(buffer, sizeof(buffer), stdin);
                insertLine(&lines, &count, &capacity, index-1, buffer);
                break;
            case 2:
                printf("Enter line index to delete: ");
                scanf("%d", &index);
                deleteLine(lines, &count, index-1);
                break;
            case 3:
                printAllLines(lines, count);
                break;
            case 4:
                shrinkToFit(&lines, count, &capacity);
                break;
            case 5:
                printf("Enter filename to save: ");
                scanf("%s", filename);
                saveToFile(lines, count, filename);
                break;
            case 6:
                printf("Enter filename to load: ");
                scanf("%s", filename);
                loadFromFile(&lines, &count, &capacity, filename);
                break;
            case 7:
                freeAll(lines, count);
                printf("Exiting editor...\n");
                return 0;
            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}

