#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure for Song
struct Song {
    char name[50];
    struct Song* next;
};

struct Song* head = NULL;

// Add Song
void addSong(char name[]) {
    struct Song* newSong = (struct Song*)malloc(sizeof(struct Song));
    strcpy(newSong->name, name);
    newSong->next = NULL;

    if (head == NULL) {
        head = newSong;
    } else {
        struct Song* temp = head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newSong;
    }
    printf("Song added successfully!\n");
}

// Display Playlist
void display() {
    if (head == NULL) {
        printf("Playlist is empty!\n");
        return;
    }

    struct Song* temp = head;
    printf("\nPlaylist:\n");
    while (temp != NULL) {
        printf("%s -> ", temp->name);
        temp = temp->next;
    }
    printf("NULL\n");
}

// Search Song
void searchSong(char key[]) {
    struct Song* temp = head;

    while (temp != NULL) {
        if (strcmp(temp->name, key) == 0) {
            printf("Song found!\n");
            return;
        }
        temp = temp->next;
    }
    printf("Song not found!\n");
}

// Delete Song
void deleteSong(char key[]) {
    struct Song *temp = head, *prev = NULL;

    if (temp != NULL && strcmp(temp->name, key) == 0) {
        head = temp->next;
        free(temp);
        printf("Song deleted!\n");
        return;
    }

    while (temp != NULL && strcmp(temp->name, key) != 0) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Song not found!\n");
        return;
    }

    prev->next = temp->next;
    free(temp);
    printf("Song deleted!\n");
}

// Main Menu
int main() {
    int choice;
    char name[50];

    while (1) {
        printf("\n--- Music Playlist Manager ---\n");
        printf("1. Add Song\n");
        printf("2. Display Playlist\n");
        printf("3. Search Song\n");
        printf("4. Delete Song\n");
        printf("5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        getchar(); // clear buffer

        switch (choice) {
            case 1:
                printf("Enter song name: ");
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = 0;
                addSong(name);
                break;

            case 2:     
                display();
                break;

            case 3:
                printf("Enter song to search: ");
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = 0;
                searchSong(name);
                break;

            case 4:
                printf("Enter song to delete: ");
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = 0;
                deleteSong(name);
                break;

            case 5:
                exit(0);

            default:
                printf("Invalid choice!\n");
        }
    }
}