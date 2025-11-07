#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct book
{
    char title[50];
    char author[50];
    char publisher[50];
    char genre[30];
    float price;
};

void addBook();
void displayBooks();
void searchBook();
void updateBook();
void deleteBook();

int main()
{
    int choice;

    while (1)
    {
        printf("\n===== LIBRARY MANAGEMENT SYSTEM =====\n");
        printf("1. Add Book Record\n");
        printf("2. Display All Books\n");
        printf("3. Search Book Record\n");
        printf("4. Update Book Record\n");
        printf("5. Delete Book Record\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1: addBook(); break;
        case 2: displayBooks(); break;
        case 3: searchBook(); break;
        case 4: updateBook(); break;
        case 5: deleteBook(); break;
        case 6: exit(0);
        default: printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}

void addBook()
{
    FILE *fp;
    struct book b;

    fp = fopen("library.txt", "a");
    if (fp == NULL)
    {
        printf("Error opening file!\n");
        return;
    }

    printf("Enter Book Title (no spaces): ");
    scanf("%s", b.title);

    printf("Enter Author Name (no spaces): ");
    scanf("%s", b.author);

    printf("Enter Publisher Name (no spaces): ");
    scanf("%s", b.publisher);

    printf("Enter Genre (no spaces): ");
    scanf("%s", b.genre);

    printf("Enter Book Price: ");
    scanf("%f", &b.price);

    fprintf(fp, "%s|%s|%s|%s|%.2f\n", b.title, b.author, b.publisher, b.genre, b.price);
    fclose(fp);

    printf("Book record added successfully!\n");
}

void displayBooks()
{
    FILE *fp;
    struct book b;
    int count = 0;

    fp = fopen("library.txt", "r");
    if (fp == NULL)
    {
        printf(" No book records found! Add some first.\n");
        return;
    }

    printf("\n==============================================================================================\n");
    printf("| %-3s | %-20s | %-15s | %-15s | %-15s | %-10s |\n",
           "No", "Title", "Author", "Publisher", "Genre", "Price");
    printf("==============================================================================================\n");

    while (fscanf(fp, "%[^|]|%[^|]|%[^|]|%[^|]|%f\n",
                  b.title, b.author, b.publisher, b.genre, &b.price) == 5)
    {
        count++;
        printf("| %-3d | %-20s | %-15s | %-15s | %-15s | %-10.2f |\n",
               count, b.title, b.author, b.publisher, b.genre, b.price);
    }

    if (count == 0)
        printf("| %-90s |\n", "No book records available!");

    printf("==============================================================================================\n");

    fclose(fp);
}

void searchBook()
{
    FILE *fp;
    struct book b;
    char searchTitle[50];
    int found = 0;

    fp = fopen("library.txt", "r");
    if (fp == NULL)
    {
        printf("No records found!\n");
        return;
    }

    printf("Enter Book Title to search: ");
    scanf("%s", searchTitle);

    while (fscanf(fp, "%[^|]|%[^|]|%[^|]|%[^|]|%f\n",
                  b.title, b.author, b.publisher, b.genre, &b.price) == 5)
    {
        if (strcmp(b.title, searchTitle) == 0)
        {
            printf("\n📘 Book Found:\n");
            printf("Title      : %s\n", b.title);
            printf("Author     : %s\n", b.author);
            printf("Publisher  : %s\n", b.publisher);
            printf("Genre      : %s\n", b.genre);
            printf("Price      : %.2f\n", b.price);
            found = 1;
        }
    }

    if (!found)
        printf("⚠️ Book record not found!\n");

    fclose(fp);
}

void updateBook()
{
    FILE *fp, *temp;
    struct book b;
    char searchTitle[50];
    int found = 0;

    fp = fopen("library.txt", "r");
    temp = fopen("temp.txt", "w");

    if (fp == NULL)
    {
        printf("No records found!\n");
        return;
    }

    printf("Enter Book Title to update: ");
    scanf("%s", searchTitle);

    while (fscanf(fp, "%[^|]|%[^|]|%[^|]|%[^|]|%f\n",
                  b.title, b.author, b.publisher, b.genre, &b.price) == 5)
    {
        if (strcmp(b.title, searchTitle) == 0)
        {
            printf("Enter new details:\n");
            printf("Enter Book Title: ");
            scanf("%s", b.title);
            printf("Enter Author Name: ");
            scanf("%s", b.author);
            printf("Enter Publisher Name: ");
            scanf("%s", b.publisher);
            printf("Enter Genre: ");
            scanf("%s", b.genre);
            printf("Enter Price: ");
            scanf("%f", &b.price);
            found = 1;
        }
        fprintf(temp, "%s|%s|%s|%s|%.2f\n", b.title, b.author, b.publisher, b.genre, b.price);
    }

    fclose(fp);
    fclose(temp);
    remove("library.txt");
    rename("temp.txt", "library.txt");

    if (found)
        printf("Book record updated successfully!\n");
    else
        printf("Book not found!\n");
}

void deleteBook()
{
    FILE *fp, *temp;
    struct book b;
    char searchTitle[50];
    int found = 0;

    fp = fopen("library.txt", "r");
    temp = fopen("temp.txt", "w");

    if (fp == NULL)
    {
        printf("No records found!\n");
        return;
    }

    printf("Enter Book Title to delete: ");
    scanf("%s", searchTitle);

    while (fscanf(fp, "%[^|]|%[^|]|%[^|]|%[^|]|%f\n",
                  b.title, b.author, b.publisher, b.genre, &b.price) == 5)
    {
        if (strcmp(b.title, searchTitle) != 0)
            fprintf(temp, "%s|%s|%s|%s|%.2f\n", b.title, b.author, b.publisher, b.genre, b.price);
        else
            found = 1;
    }

    fclose(fp);
    fclose(temp);
    remove("library.txt");
    rename("temp.txt", "library.txt");

    if (found)
        printf("Book record deleted successfully!\n");
    else
        printf(" Book not found!\n");
}