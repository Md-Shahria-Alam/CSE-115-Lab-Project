#include <stdio.h>

struct Booking {
    int ticketNo;
    char name[50];
    char movie[50];
    char showtime[20];
    int seat;
    float price;
};


void generateTicket(struct Booking b) {
    printf("MOVIE TICKET\n");
    printf(" Ticket No : %d\n", b.ticketNo);
    printf(" Name      : %s\n", b.name);
    printf(" Movie     : %s\n", b.movie);
    printf(" Showtime  : %s\n", b.showtime);
    printf(" Seat No   : %d\n", b.seat);
    printf(" Price     : %.2f Tk\n", b.price);
}


void saveBooking(struct Booking b) {
    FILE *fp = fopen("bookings.txt", "a");
    if (fp == NULL) {
        printf("Could not open file!\n");
        return;
    }
    fprintf(fp, "%d %s %s %s %d %.2f\n",
            b.ticketNo, b.name, b.movie, b.showtime, b.seat, b.price);
    fclose(fp);
    printf("Booking saved!\n");
}


void viewBookings() {
    struct Booking b;
    int count = 0;
    FILE *fp = fopen("bookings.txt", "r");
    if (fp == NULL) {
        printf("No bookings yet.\n");
        return;
    }
    printf("\n%-8s %-12s %-15s %-8s %-6s %-8s\n",
           "Ticket", "Name", "Movie", "Time", "Seat", "Price");
    while (fscanf(fp, "%d %49s %49s %19s %d %f", &b.ticketNo, b.name,
                  b.movie, b.showtime, &b.seat, &b.price) == 6) {
        printf("%-8d %-12s %-15s %-8s %-6d %-8.2f\n",
               b.ticketNo, b.name, b.movie, b.showtime, b.seat, b.price);
        count++;
    }
    fclose(fp);
    if (count == 0)
        printf("No bookings yet.\n");
}


int main() {
    struct Booking b;
    int choice;
    int nextTicket = 1001;

    while (1) {
        printf("Ticket & Records\n");
        printf("1. New Booking (Generate + Save Ticket)\n");
        printf("2. View All Bookings\n");
        printf("3. Exit\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1)
            break;

        if (choice == 1) {
            
            printf("Customer name: ");
            scanf("%49s", b.name);
            printf("Movie name: ");
            scanf("%49s", b.movie);
            printf("Showtime (e.g. 6:00PM): ");
            scanf("%19s", b.showtime);
            printf("Seat number: ");
            scanf("%d", &b.seat);
            printf("Price: ");
            scanf("%f", &b.price);

            b.ticketNo = nextTicket++;
            generateTicket(b);
            saveBooking(b);
        } else if (choice == 2) {
            viewBookings();
        } else if (choice == 3) {
            printf("Goodbye!\n");
            break;
        } else {
            printf("Wrong choice!\n");
        }
    }
    return 0;
}
