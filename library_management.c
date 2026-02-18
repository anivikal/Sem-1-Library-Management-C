#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_BOOKS 100

// Structure to hold book details
struct Book {
    int id;
    char title[100];
    char author[50];
    int isAvailable; // 1 for Yes, 0 for No
};

struct Book library[MAX_BOOKS];
int bookCount = 0;

// Function to add a new book
void addBook() {
    if (bookCount >= MAX_BOOKS) {
        printf("\n[Error] Library capacity reached!\n");
        return;
    }
    
    printf("\n--- Add a New Book ---\n");
    printf("Enter Book ID: ");
    scanf("%d", &library[bookCount].id);
    getchar(); // Clear newline character from buffer

    printf("Enter Book Title: ");
    fgets(library[bookCount].title, sizeof(library[bookCount].title), stdin);
    library[bookCount].title[strcspn(library[bookCount].title, "\n")] = 0; // Remove newline

    printf("Enter Author Name: ");
    fgets(library[bookCount].author, sizeof(library[bookCount].author), stdin);
    library[bookCount].author[strcspn(library[bookCount].author, "\n")] = 0;

    library[bookCount].isAvailable = 1; // 1 means Available
    bookCount++;
    printf("[Success] Book added successfully!\n");
}

// Function to display all books
void displayBooks() {
    if (bookCount == 0) {
        printf("\n[Info] No books currently in the library.\n");
        return;
    }
    
    printf("\n============================= LIBRARY CATALOG =============================\n");
    printf("%-5s %-30s %-20s %-10s\n", "ID", "Title", "Author", "Status");
    printf("---------------------------------------------------------------------------\n");
    for (int i = 0; i < bookCount; i++) {
        printf("%-5d %-30s %-20s %-10s\n", 
            library[i].id, 
            library[i].title, 
            library[i].author,
            library[i].isAvailable ? "Available" : "Borrowed");
    }
    printf("===========================================================================\n");
}

// Function to search for a book by title
void searchBook() {
    if (bookCount == 0) {
        printf("\n[Info] Library is empty. Nothing to search.\n");
        return;
    }

    char searchQ[100];
    printf("\nEnter the title to search: ");
    getchar(); // Clear buffer
    fgets(searchQ, sizeof(searchQ), stdin);
    searchQ[strcspn(searchQ, "\n")] = 0;

    int found = 0;
    for (int i = 0; i < bookCount; i++) {
        // Case-insensitive sub-string search using strstr (simulated basic search)
        if (strstr(library[i].title, searchQ) != NULL) {
            if (!found) {
                printf("\n--- Search Results ---\n");
            }
            printf("ID: %d | Title: %s | Author: %s | Status: %s\n", 
                library[i].id, library[i].title, library[i].author, 
                library[i].isAvailable ? "Available" : "Borrowed");
            found = 1;
        }
    }
    if (!found) {
        printf("\n[Info] No books found matching '%s'.\n", searchQ);
    }
}

int main() {
    int choice;

    while (1) {
        printf("\n====== LIBRARY MANAGEMENT SYSTEM ======\n");
        printf("1. Add a New Book\n");
        printf("2. Display All Books\n");
        printf("3. Search Book by Title\n");
        printf("4. Exit\n");
        printf("=======================================\n");
        printf("Enter your choice (1-4): ");
        
        if (scanf("%d", &choice) != 1) {
            printf("[Error] Invalid input. Please enter a number.\n");
            while(getchar() != '\n'); // Clear bad input
            continue;
        }

        switch (choice) {
            case 1: addBook(); break;
            case 2: displayBooks(); break;
            case 3: searchBook(); break;
            case 4: 
                printf("\nExiting System. Goodbye!\n");
                exit(0);
            default:
                printf("\n[Error] Invalid choice. Please select 1-4.\n");
        }
    }
    return 0;
}