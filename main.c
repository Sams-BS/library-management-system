/*
 * Library Management System
 * CSE 103 Mini Project
 *
 * A simple menu-driven program to register users, search users and books,
 * add and remove books, and update user accounts.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#define SLEEP_SECONDS(s) Sleep((s) * 1000)
#else
#include <unistd.h>
#define SLEEP_SECONDS(s) sleep(s)
#endif

#define MAX_USERS 1000
#define MAX_BOOKS 1000

struct user
{
    int activation;
    char name[100];
    char phone[100];
    char address[100];
};

struct book
{
    char name[50];
    char isbn[50];
    char author[50];
    int copy;
};

struct user list[MAX_USERS];
struct book bookList[MAX_BOOKS];

void registration(struct user list[], int num);
void userSearch(struct user list[], int num);
void bookSearch(struct book bookList[], int num);
void addBook(struct book bookList[], int num);
int removeBook(struct book bookList[], int num);
void updateUser(struct user list[], int num);

/* Safe replacement for gets(): reads one line and removes the trailing newline. */
void readLine(char *buffer, int size)
{
    if (fgets(buffer, size, stdin) == NULL)
    {
        buffer[0] = '\0';
        return;
    }
    size_t len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n')
    {
        buffer[len - 1] = '\0';
    }
    else
    {
        /* Line was longer than the buffer: throw away the rest of it. */
        int c;
        while ((c = getchar()) != '\n' && c != EOF)
            ;
    }
}

/* Reads a whole line and turns it into a number. Returns -1 if it is not a number. */
int readInt(void)
{
    char line[100];
    char *end;
    readLine(line, sizeof(line));
    long value = strtol(line, &end, 10);
    if (end == line)
    {
        return -1;
    }
    return (int)value;
}

int main()
{
    int option;
    int num = 0;
    int bookCopy = 0;

    while (1)
    {
        printf("\n*******Library Management System********\n");
        printf("\nPress 1 for Registration\n");
        printf("\nPress 2 for Search\n");
        printf("\nPress 3 for Add book\n");
        printf("\nPress 4 for Remove book\n");
        printf("\nPress 5 for Update Account\n");
        printf("\nPress 6 for Exit\n");
        printf("_______________________________________________________\n");
        printf("Choose option : ");

        if (feof(stdin))
        {
            break;
        }
        option = readInt();

        if (option == 1)
        {
            if (num >= MAX_USERS)
            {
                printf("USER LIST IS FULL!!\n");
            }
            else
            {
                registration(list, num);
                num++;
            }
        }
        else if (option == 2)
        {
            int search;
            printf("Press 1 for User search\n");
            printf("Press 2 for Book search\n");
            printf("--- ---\n");
            search = readInt();

            if (search == 1)
            {
                if (num > 0)
                    userSearch(list, num);
                else
                    printf("NO USER FOUND!!\n");
            }
            else if (search == 2)
            {
                bookSearch(bookList, bookCopy);
            }
            else
            {
                printf("INVALID OPTION!!\n");
            }
        }
        else if (option == 3)
        {
            if (bookCopy >= MAX_BOOKS)
            {
                printf("BOOK LIST IS FULL!!\n");
            }
            else
            {
                addBook(bookList, bookCopy);
                bookCopy++;
            }
        }
        else if (option == 4)
        {
            bookCopy = removeBook(bookList, bookCopy);
        }
        else if (option == 5)
        {
            updateUser(list, num);
        }
        else if (option == 6)
        {
            printf("Thank you...\n");
            printf("Exiting in 3 second...\n");
            fflush(stdout);
            SLEEP_SECONDS(3);
            exit(0);
        }
        else
        {
            printf("INVALID OPTION!! Please choose 1 to 6.\n");
        }
    }

    return 0;
}

void registration(struct user list[], int num)
{
    printf("USER REGISTRATION\n");
    printf("name : ");
    readLine(list[num].name, sizeof(list[num].name));
    printf("phone : ");
    readLine(list[num].phone, sizeof(list[num].phone));
    printf("address : ");
    readLine(list[num].address, sizeof(list[num].address));
    list[num].activation = 1;
    printf("REGISTRATION SUCCESSFUL!!!!\n");
}

void userSearch(struct user list[], int num)
{
    char checkPhone[100];
    int i;
    int flag = 0;

    printf("Enter phone number\n");
    readLine(checkPhone, sizeof(checkPhone));

    for (i = 0; i < num; i++)
    {
        if (strcmp(checkPhone, list[i].phone) == 0)
        {
            flag = 1;
            break;
        }
    }

    if (flag == 1)
    {
        printf("USER INFORMATION\n");
        if (list[i].activation == 1)
        {
            printf("User Activation : Active User\n");
            printf("Name : %s\n", list[i].name);
            printf("Phone number : %s\n", list[i].phone);
            printf("User Address : %s\n", list[i].address);
        }
    }
    else
    {
        printf("NO USER FOUND!!\n");
    }
}

void bookSearch(struct book bookList[], int num)
{
    int i;
    int flagB = 0;
    char newIsbn[50];

    printf("Enter Book ISBN : ");
    readLine(newIsbn, sizeof(newIsbn));

    for (i = 0; i < num; i++)
    {
        if (strcmp(newIsbn, bookList[i].isbn) == 0)
        {
            flagB = 1;
            break;
        }
    }

    if (flagB == 1)
    {
        printf("BOOK INFORMATION\n");
        printf("Book name : %s\n", bookList[i].name);
        printf("Author name : %s\n", bookList[i].author);
        printf("ISBN number : %s\n", bookList[i].isbn);
        printf("Number of copy : %d\n", bookList[i].copy);
    }
    else
    {
        printf("NO BOOK FOUND!!\n");
    }
}

void addBook(struct book bookList[], int num)
{
    printf("BOOK INFORMATION\n");
    printf("Book name : ");
    readLine(bookList[num].name, sizeof(bookList[num].name));
    printf("Author name : ");
    readLine(bookList[num].author, sizeof(bookList[num].author));
    printf("ISBN number : ");
    readLine(bookList[num].isbn, sizeof(bookList[num].isbn));
    printf("Number of copy : ");
    bookList[num].copy = readInt();
    while (bookList[num].copy < 0)
    {
        printf("Please enter a valid number : ");
        bookList[num].copy = readInt();
    }
    printf("BOOK SUBMITTED!!\n");
}

/* Returns the new number of books (one less if a book was removed). */
int removeBook(struct book bookList[], int num)
{
    char removeIsbn[50];
    int i;
    int flagR = 0;

    printf("Enter Book ISBN to remove: ");
    readLine(removeIsbn, sizeof(removeIsbn));

    for (i = 0; i < num; i++)
    {
        if (strcmp(removeIsbn, bookList[i].isbn) == 0)
        {
            flagR = 1;
            break;
        }
    }

    if (flagR == 1)
    {
        /* Shift the remaining books to fill the gap left by the removed book */
        for (int j = i; j < num - 1; j++)
        {
            bookList[j] = bookList[j + 1];
        }
        printf("BOOK REMOVED SUCCESSFULLY!\n");
        num--; /* Decrement the total number of books */
    }
    else
    {
        printf("NO BOOK FOUND TO REMOVE!\n");
    }
    return num;
}

void updateUser(struct user list[], int num)
{
    int i;
    int flagU = 0;
    char phoneCheck[100];

    printf("Enter user phone number : ");
    readLine(phoneCheck, sizeof(phoneCheck));

    for (i = 0; i < num; i++)
    {
        if (strcmp(phoneCheck, list[i].phone) == 0)
        {
            flagU = 1;
            break;
        }
    }

    if (flagU == 1)
    {
        printf("USER UPDATE\n");
        printf("Update name : ");
        readLine(list[i].name, sizeof(list[i].name));
        printf("Update phone : ");
        readLine(list[i].phone, sizeof(list[i].phone));
        printf("Update address : ");
        readLine(list[i].address, sizeof(list[i].address));
        list[i].activation = 1;
        printf("UPDATE SUCCESSFUL!!!\n");
    }
    else
    {
        printf("NO USER FOUND!!!\n");
    }
}
