// Function 1: Read and display all movies from the file
void showMoviesFromFile() {
    FILE *file = fopen("movies.txt", "r");
    char id[20], name[50];

    if (file == NULL) {
        printf("Oops! Could not find movies.txt.\n");
        return;
    }

    printf("\n--- MOVIES PLAYING TODAY ---\n");
    while (fscanf(file, "%s %s", id, name) != EOF) {
        printf("  [%s]  %s\n", id, name);
    }
    printf("----------------------------\n");

    fclose(file);
}

// Function 2: Fetch the movie name from the file using the Movie ID
int getMovieFromFile(char searchId[], char movieName[]) {
    FILE *file = fopen("movies.txt", "r");
    char id[20], name[50];

    if (file == NULL) {
        return 0;
    }

    while (fscanf(file, "%s %s", id, name) != EOF) {
        if (strcmp(id, searchId) == 0) {
            strcpy(movieName, name); // Save the matching movie name
            fclose(file);
            return 1; // Found!
        }
    }

    fclose(file);
    return 0; // Not found
}

// Function 3: Print the ticket with the customer's chosen seat
void printTicket(char customerName[], char movieId[], char movieName[], int seatNumber) {
    printf("\n========================================\n");
    printf("            STARLIGHT CINEMA            \n");
    printf("========================================\n");
    printf("  Customer Name : %s\n", customerName);
    printf("  Movie Name    : %s\n", movieName);
    printf("  Movie ID      : %s\n", movieId);
    printf("  Seat Number   : %d\n", seatNumber);
    printf("  Status        : CONFIRMED\n");
    printf("----------------------------------------\n");
    printf("  Enjoy the show, %s!\n", customerName);
    printf("========================================\n");
}

// Function 4: Main booking flow (calls the file functions and asks for seat)
void bookMovieTicket() {
    char customerName[50];
    char movieId[20];
    char movieName[50];
    int seatNumber;

    printf("Welcome to Starlight Cinema!\n");

    // 1. Call the function to show movies from the file
    showMoviesFromFile();

    // 2. Ask customer for their name and movie ID
    printf("\nEnter your first name: ");
    scanf("%s", customerName);

    printf("Enter the Movie ID you want (e.g., M101): ");
    scanf("%s", movieId);

    // 3. Call the function to get the movie name from the file
    if (getMovieFromFile(movieId, movieName) == 1) {

        // 4. Ask the customer to pick their own seat
        printf("Great! '%s' is available.\n", movieName);
        printf("Choose your seat number (1 - 50): ");
        scanf("%d", &seatNumber);

        // 5. Call the function to print the final ticket
        printTicket(customerName, movieId, movieName, seatNumber);

    } else {
        printf("\nSorry %s, Movie ID '%s' was not found in the file.\n", customerName, movieId);
    }
}
