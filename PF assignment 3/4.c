#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;           
    int popularity;   
    int lastAccess;   
} Book;

int main() {
    int capacity, Q;
    scanf("%d %d", &capacity, &Q);

    Book *shelf = malloc(sizeof(Book) * capacity);
    if (!shelf) {
        printf("Memory allocation failed!\n");
        return 1;
    }

    int count = 0;   
    int recencyCounter = 0;  

    char operation[10];
    int x, y;
int i;
    for (i = 0; i < Q; i++) {
        scanf("%s", operation);

        if (strcmp(operation, "ADD") == 0) {
            scanf("%d %d", &x, &y);
            recencyCounter++;

            int found = 0;
            int j;
            for (j = 0; j < count; j++) {
                if (shelf[j].id == x) {
                    // Update existing book
                    shelf[j].popularity = y;
                    shelf[j].lastAccess = recencyCounter;
                    found = 1;
                    break;
                }
            }

            if (!found) {
                if (count < capacity) {
                   
                    shelf[count].id = x;
                    shelf[count].popularity = y;
                    shelf[count].lastAccess = recencyCounter;
                    count++;
                } else {
                  
                    int lruIndex = 0;
                    int j;
                    for (j = 1; j < count; j++) {
                        if (shelf[j].lastAccess < shelf[lruIndex].lastAccess)
                            lruIndex = j;
                    }
                   
                    shelf[lruIndex].id = x;
                    shelf[lruIndex].popularity = y;
                    shelf[lruIndex].lastAccess = recencyCounter;
                }
            }
        }

        else if (strcmp(operation, "ACCESS") == 0) {
            scanf("%d", &x);
            recencyCounter++;

            int found = 0;
            int j;
            for (j = 0; j < count; j++) {
                if (shelf[j].id == x) {
                    printf("%d\n", shelf[j].popularity);
                    shelf[j].lastAccess = recencyCounter;  
                    found = 1;
                    break;
                }
            }
            if (!found) {
                printf("-1\n");
            }
        }
    }

    free(shelf);
    return 0;
}

