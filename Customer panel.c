
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
void clearInputBuffer();
void viewMovies();
void viewMovieDetails();
void viewShowtimes();
void customerPanel();

// ==========================================
//       MOVIE TICKET MANAGEMENT SYSTEM
//              MEMBER 4: CUSTOMER PANEL
// ==========================================

#define TOTAL_MOVIES 12


// Movie Structure
struct Movie {
    int id;
    char name[60];
    char industry[30];
    char language[20];
    char genre[30];
    char duration[20];
    float price;
    char showtimes[3][15];
};

// Movie Database
struct Movie movies[TOTAL_MOVIES] = {

    {1, "Baahubali 2", "South Indian", "Telugu",
     "Action", "2h 47m", 300,
     {"10:00 AM", "2:00 PM", "7:00 PM"}},

    {2, "RRR", "South Indian", "Telugu",
     "Action Drama", "3h 7m", 300,
     {"11:00 AM", "3:00 PM", "8:00 PM"}},

    {3, "KGF Chapter 2", "South Indian", "Kannada",
     "Action", "2h 48m", 280,
     {"10:30 AM", "4:00 PM", "9:00 PM"}},

    {4, "Pushpa 2", "South Indian", "Telugu",
     "Action Drama", "3h 20m", 300,
     {"9:00 AM", "1:00 PM", "6:00 PM"}},

    {5, "Jawan", "Bollywood", "Hindi",
     "Action Thriller", "2h 49m", 250,
     {"10:00 AM", "2:30 PM", "7:30 PM"}},

    {6, "Pathaan", "Bollywood", "Hindi",
     "Action", "2h 26m", 250,
     {"11:00 AM", "3:00 PM", "8:00 PM"}},

    {7, "Dangal", "Bollywood", "Hindi",
     "Sports Drama", "2h 41m", 220,
     {"9:30 AM", "1:30 PM", "6:30 PM"}},

    {8, "Animal", "Bollywood", "Hindi",
     "Action Drama", "3h 21m", 250,
     {"10:30 AM", "4:00 PM", "9:00 PM"}},

    {9, "Avatar", "Hollywood", "English",
     "Sci-Fi", "2h 42m", 350,
     {"10:00 AM", "2:00 PM", "7:00 PM"}},

    {10, "Avengers Endgame", "Hollywood", "English",
     "Superhero", "3h 1m", 350,
     {"11:00 AM", "3:00 PM", "8:00 PM"}},

    {11, "Titanic", "Hollywood", "English",
     "Romance", "3h 15m", 300,
     {"9:00 AM", "1:00 PM", "6:00 PM"}},

    {12, "Jurassic World", "Hollywood", "English",
     "Adventure", "2h 4m", 300,
     {"10:30 AM", "3:30 PM", "8:30 PM"}}
};


// ==========================================
//          INPUT VALIDATION FUNCTION
// ==========================================

void clearInputBuffer() {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}


// ==========================================
//          FUNCTION 1: VIEW MOVIES
// ==========================================

void viewMovies() {

    int i;

    system("cls");

    printf("\n");
    printf("============================================================\n");
    printf("                     AVAILABLE MOVIES                       \n");
    printf("============================================================\n");

    printf("%-5s %-25s %-18s %-12s\n",
           "ID", "MOVIE NAME", "INDUSTRY", "PRICE");

    printf("------------------------------------------------------------\n");

    for (i = 0; i < TOTAL_MOVIES; i++) {

        printf("%-5d %-25s %-18s %-12.2f\n",
               movies[i].id,
               movies[i].name,
               movies[i].industry,
               movies[i].price);
    }

    printf("============================================================\n");
}


// ==========================================
//       FUNCTION 2: VIEW MOVIE DETAILS
// ==========================================

void viewMovieDetails() {

    int id, i;
    int found = 0;

    system("cls");

    printf("\n");
    printf("============================================\n");
    printf("              MOVIE DETAILS                 \n");
    printf("============================================\n");

    printf("\nEnter Movie ID: ");

    if (scanf("%d", &id) != 1) {
        printf("\nInvalid input! Please enter a number.\n");
        clearInputBuffer();
        return;
    }

    for (i = 0; i < TOTAL_MOVIES; i++) {

        if (movies[i].id == id) {

            found = 1;

            printf("\n--------------------------------------------\n");

            printf("Movie Name : %s\n", movies[i].name);
            printf("Industry   : %s\n", movies[i].industry);
            printf("Language   : %s\n", movies[i].language);
            printf("Genre      : %s\n", movies[i].genre);
            printf("Duration   : %s\n", movies[i].duration);
            printf("Ticket Price: %.2f BDT\n", movies[i].price);

            printf("--------------------------------------------\n");

            break;
        }
    }

    if (found == 0) {
        printf("\nMovie not found! Invalid Movie ID.\n");
    }
}


// ==========================================
//        FUNCTION 3: SEE SHOWTIMES
// ==========================================

void viewShowtimes() {

    int id, i, j;
    int found = 0;

    system("cls");

    printf("\n");
    printf("============================================\n");
    printf("             AVAILABLE SHOWTIMES            \n");
    printf("============================================\n");

    printf("\nEnter Movie ID: ");

    if (scanf("%d", &id) != 1) {
        printf("\nInvalid input! Please enter a number.\n");
        clearInputBuffer();
        return;
    }

    for (i = 0; i < TOTAL_MOVIES; i++) {

        if (movies[i].id == id) {

            found = 1;

            printf("\nMovie Name: %s\n", movies[i].name);

            printf("\nAvailable Showtimes:\n");
            printf("--------------------------------------------\n");

            for (j = 0; j < 3; j++) {

                printf("%d. %s\n",
                       j + 1,
                       movies[i].showtimes[j]);
            }

            printf("--------------------------------------------\n");

            break;
        }
    }

    if (found == 0) {
        printf("\nMovie not found! Invalid Movie ID.\n");
    }
}


// ==========================================
//          CUSTOMER PANEL FUNCTION
// ==========================================

void customerPanel() {

    int choice;

    do {

        system("cls");

        printf("\n");
        printf("================================================\n");
        printf("           MOVIE TICKET MANAGEMENT SYSTEM       \n");
        printf("================================================\n");

        printf("\n");
        printf("                 CUSTOMER PANEL                 \n");

        printf("\n");
        printf("------------------------------------------------\n");
        printf("  1. View Movies\n");
        printf("  2. View Movie Details\n");
        printf("  3. See Showtimes\n");
        printf("  4. Back to Main Menu\n");
        printf("------------------------------------------------\n");

        printf("\nEnter Your Choice: ");

        if (scanf("%d", &choice) != 1) {

            printf("\nInvalid input! Please enter a number.\n");

            clearInputBuffer();

            printf("\nPress Enter to continue...");
            getchar();

            continue;
        }

        switch (choice) {

            case 1:
                viewMovies();
                break;

            case 2:
                viewMovieDetails();
                break;

            case 3:
                viewShowtimes();
                break;

            case 4:
                system("cls");
                printf("\nReturning to Main Menu...\n");
                break;

            default:
                printf("\nInvalid Choice! Please try again.\n");
        }

        if (choice >= 1 && choice <= 3) {

            printf("\nPress Enter to continue...");
            getchar();
            getchar();
        }

        else if (choice < 1 || choice > 4) {

            printf("\nPress Enter to continue...");
            getchar();
            getchar();
        }

    } while (choice != 4);
}


// ==========================================
//            MAIN FUNCTION
//       FOR STANDALONE EXECUTION
// ==========================================

int main() {

    customerPanel();

    return 0;
}
