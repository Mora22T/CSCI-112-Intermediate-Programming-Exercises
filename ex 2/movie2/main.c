#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

#define MAX_MOVIES 5
#define MAX_SEATS 10

typedef struct {
    char title[50];
    char time[10];
    int seats[MAX_SEATS];
} Movie;

Movie movies[MAX_MOVIES];
int numMovies = 0;

void initializeMovies(Movie *movies, int *numMovies) {
    strcpy(movies[0].title, "Shawshank Redemption");
    strcpy(movies[0].time, "12:00");

    strcpy(movies[1].title, "The Godfather");
    strcpy(movies[1].time, "15:00");

    strcpy(movies[2].title, "Pulp Fiction");
    strcpy(movies[2].time, "18:00");

    strcpy(movies[3].title, "12 Angry Men");
    strcpy(movies[3].time, "20:00");

    strcpy(movies[4].title, "Schindler's List");
    strcpy(movies[4].time, "22:00");

    for (int i = 0; i < MAX_MOVIES; i++) {
        for (int j = 0; j < MAX_SEATS; j++) {
            movies[i].seats[j] = 0;
        }
    }
    *numMovies = MAX_MOVIES;
}

void saveMovies(Movie *movies, int numMovies) {
    FILE *file = fopen("reservations.txt", "w");
    if (!file) {
        perror("Could not open reservations.txt");
        exit(1);
    }
    for (int i = 0; i < numMovies; i++) {
        fprintf(file, "%s,%s,", movies[i].title, movies[i].time);
        for (int j = 0; j < MAX_SEATS; j++) {
            fprintf(file, "%d", movies[i].seats[j]);
            if (j < MAX_SEATS - 1) fprintf(file, ",");
        }
        fprintf(file, "\n");
    }
    fclose(file);
}

void displayMovies(Movie *movies, int numMovies) {
    for (int i = 0; i < numMovies; i++) {
        printf("%d. %s (%s)\n", i + 1, movies[i].title, movies[i].time);
    }
}

void displaySeats(Movie *movie) {
    printf("Seating for %s (%s):\n", movie->title, movie->time);
    for (int i = 0; i < MAX_SEATS; i++) {
        if (movie->seats[i] == 0) {
            printf("[ ]");
        } else {
            printf("[X]");
        }
        if ((i + 1) % 5 == 0) {
            printf("\n");
        }
    }
}

void bookTicket(Movie *movies, int numMovies) {
    int movieIndex, seatNumber;
    displayMovies(movies, numMovies);
    printf("Choose a movie (1-%d): ", numMovies);
    scanf("%d", &movieIndex);
    movieIndex--;
    if (movieIndex < 0 || movieIndex >= numMovies) {
        printf("Invalid movie selection.\n");
        return;
    }
    displaySeats(&movies[movieIndex]);
    printf("Choose a seat (1-%d): ", MAX_SEATS);
    scanf("%d", &seatNumber);
    seatNumber--;
    if (seatNumber < 0 || seatNumber >= MAX_SEATS || movies[movieIndex].seats[seatNumber] == 1) {
        printf("Invalid or already booked seat.\n");
        return;
    }
    movies[movieIndex].seats[seatNumber] = 1;
    saveMovies(movies, numMovies);
    printf("Ticket booked successfully.\n");
}

void cancelTicket(Movie *movies, int numMovies) {
    int movieIndex, seatNumber;
    displayMovies(movies, numMovies);
    printf("Choose a movie (1-%d): ", numMovies);
    scanf("%d", &movieIndex);
    movieIndex--;
    if (movieIndex < 0 || movieIndex >= numMovies) {
        printf("Invalid movie selection.\n");
        return;
    }
    displaySeats(&movies[movieIndex]);
    printf("Choose a seat to cancel (1-%d): ", MAX_SEATS);
    scanf("%d", &seatNumber);
    seatNumber--;
    if (seatNumber < 0 || seatNumber >= MAX_SEATS || movies[movieIndex].seats[seatNumber] == 0) {
        printf("Invalid or not booked seat.\n");
        return;
    }
    movies[movieIndex].seats[seatNumber] = 0;
    saveMovies(movies, numMovies);
    printf("Reservation cancelled successfully.\n");
}

void setConsoleColor(WORD color) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, color);
}

int main() {
    initializeMovies(movies, &numMovies);
    int choice;
    while (1) {
        setConsoleColor(FOREGROUND_RED);
        printf("\nMovie Ticket Booking System\n");
        printf("1. Display Movies\n");
        printf("2. Book Ticket\n");
        printf("3. Cancel Ticket\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        setConsoleColor(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_RED);
        switch (choice) {
            case 1:
                displayMovies(movies, numMovies);
                break;
            case 2:
                bookTicket(movies, numMovies);
                break;
            case 3:
                cancelTicket(movies, numMovies);
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    return 0;
}
