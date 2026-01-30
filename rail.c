#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct Ticket {
    int ticket_no;
    char name[50];
    int age;
    char train_name[50];
    float price;
};

void viewTickets();

void bookTicket() {
    struct Ticket t;
    FILE *fp = fopen("tickets.dat", "ab+");

    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    printf("Enter Name: ");
    scanf("%s", t.name);

    printf("Enter Age: ");
    scanf("%d", &t.age);

    t.ticket_no = rand() % 1000;
    t.price = 500.0;

    fwrite(&t, sizeof(struct Ticket), 1, fp);
    fclose(fp);

    printf("Ticket Booked Successfully! Your ID: %d\n", t.ticket_no);
}

int main() {
    int choice;
    while (1) {
        printf("\n--- RAILWAY BOOKING SYSTEM ---\n");
        printf("1. Book Ticket\n2. View Tickets\n3. Exit\nEnter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                bookTicket();
                break;
            case 2:
                viewTickets();
                break;
            case 3:
                return 0;
            default:
                printf("Invalid choice!\n");
        }
    }
}

void viewTickets() {
    struct Ticket t;
    FILE *fp = fopen("tickets.dat", "rb");

    if (fp == NULL) {
        printf("\nError: No records found or file could not be opened.\n");
        return;
    }

    printf("\n--- BOOKED TICKETS ---\n");
    printf("%-10s %-20s %-5s %-10s\n", "Ticket ID", "Name", "Age", "Price");
    printf("--------------------------------------------------\n");

    while (fread(&t, sizeof(struct Ticket), 1, fp) == 1) {
        printf("%-10d %-20s %-5d $%-10.2f\n", t.ticket_no, t.name, t.age, t.price);
    }

    fclose(fp);
}
