
#include <stdio.h>
#include <string.h>
void addShowtime();
void viewShowtimes();
void setTicketPrice();


#define MAX 100

struct Showtime {
    char movieName[50];
    char time[30];
    float ticketPrice;
};

struct Showtime shows[MAX];
int count = 0;

// Function 1: Add Showtime
void addShowtime() {
    if (count >= MAX) {
        printf("\nShowtime list is full!\n");
        return;
    }

    printf("\nEnter Movie Name: ");
    fgets(shows[count].movieName, 50, stdin);
    shows[count].movieName[strcspn(shows[count].movieName, "\n")] = '\0';

    printf("Enter Showtime (e.g. 10:00 AM): ");
    fgets(shows[count].time, 30, stdin);
    shows[count].time[strcspn(shows[count].time, "\n")] = '\0';

    shows[count].ticketPrice = 0;

    count++;

    printf("\nShowtime added successfully!\n");
}

// Function 2: View Showtimes
void viewShowtimes() {
    if (count == 0) {
        printf("\nNo showtimes available!\n");
        return;
    }

    printf("\n------ Available Showtimes ------\n");

    for (int i = 0; i < count; i++) {
        printf("\nShowtime ID: %d\n", i + 1);
        printf("Movie Name: %s\n", shows[i].movieName);
        printf("Time: %s\n", shows[i].time);
        printf("Ticket Price: %.2f\n", shows[i].ticketPrice);
    }
}

// Function 3: Set Ticket Price
void setTicketPrice() {
    int id;
    float price;

    if (count == 0) {
        printf("\nNo showtimes available!\n");
        return;
    }

    viewShowtimes();

    printf("\nEnter Showtime ID: ");
    scanf("%d", &id);

    if (id < 1 || id > count) {
        printf("\nInvalid Showtime ID!\n");
        return;
    }

    printf("Enter New Ticket Price: ");
    scanf("%f", &price);

    if (price < 0) {
        printf("\nInvalid ticket price!\n");
        return;
    }

    shows[id - 1].ticketPrice = price;

    printf("\nTicket price updated successfully!\n");
}

// Main Function
int main() {
    int choice;

    do {
        printf("\n===== SHOWTIME MANAGEMENT =====\n");
        printf("1. Add Showtime\n");
        printf("2. View Showtimes\n");
        printf("3. Set Ticket Price\n");
        printf("4. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1:
                addShowtime();
                break;

            case 2:
                viewShowtimes();
                break;

            case 3:
                setTicketPrice();
                break;

            case 4:
                printf("\nExiting Showtime Management...\n");
                break;

            default:
                printf("\nInvalid Choice!\n");
        }

    } while (choice != 4);

    return 0;
}

