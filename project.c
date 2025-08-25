#include <stdio.h> 
#include <stdlib.h> 
#include <string.h> 
// Constants 
#define ROWS 5 
#define COLS 5 
#define MAX_MOVIES 5 
// Movie structure 
typedef struct { 
int id; 
char name[50]; 
char timing[10]; 
float price; 
int seats[ROWS][COLS]; // 0 for available, 1 for booked 
} Movie; 
// Function prototypes 
void initializeMovies(Movie movies[], int size); 
void displayMovies(Movie movies[], int size); 
void displaySeats(int seats[ROWS][COLS]); 
void bookSeat(Movie *movie); 
void cancelSeat(Movie *movie); 
void showMenu(); 
// Main function 
int main() { 
Movie movies[MAX_MOVIES]; 
int choice; 
// Initialize movies 
initializeMovies(movies, MAX_MOVIES); 
// Main menu loop 
while (1) { 
showMenu(); 
printf("\nEnter your choice: "); 
scanf("%d", &choice); 
switch (choice) { 
case 1: 
displayMovies(movies, MAX_MOVIES); 
break; 
case 2: { 
int movieId; 
printf("\nEnter Movie ID to book a seat: "); 
scanf("%d", &movieId); 
if (movieId > 0 && movieId <= MAX_MOVIES) { 
bookSeat(&movies[movieId - 1]); 
} else { 
printf("Invalid Movie ID!\n"); 
} 
break; 
} 
case 4: { 
int movieId; 
printf("\nEnter Movie ID to cancel a seat: "); 
scanf("%d", &movieId); 
if (movieId > 0 && movieId <= MAX_MOVIES) { 
cancelSeat(&movies[movieId - 1]); 
} else { 
printf("Invalid Movie ID!\n"); 
         
} 
break; 
} 
case 3: 
printf("\nThank you for using the Movie Booking System. Goodbye!\n"); 
exit(0); 
default: 
printf("Invalid choice! Please try again.\n"); 
} 
} 
return 0; 
} 
// Function to initialize movie data 
void initializeMovies(Movie movies[], int size) { 
strcpy(movies[0].name, "Pushpa: The Rise"); 
strcpy(movies[0].timing, "10:00 AM"); 
movies[0].price = 150.0; 
movies[0].id = 1; 
memset(movies[0].seats, 0, sizeof(movies[0].seats)); 
strcpy(movies[1].name, "Kantara"); 
strcpy(movies[1].timing, "1:00 PM"); 
movies[1].price = 200.0; 
movies[1].id = 2; 
memset(movies[1].seats, 0, sizeof(movies[1].seats)); 
strcpy(movies[2].name, "RRR"); 
strcpy(movies[2].timing, "4:00 PM"); 
movies[2].price = 180.0; 
movies[2].id = 3; 
memset(movies[2].seats, 0, sizeof(movies[2].seats)); 
strcpy(movies[3].name, "Baahubali: The Beginning"); 
strcpy(movies[3].timing, "7:00 PM"); 
movies[3].price = 220.0; 
movies[3].id = 4; 
memset(movies[3].seats, 0, sizeof(movies[3].seats)); 
strcpy(movies[4].name, "Spider-Man: No Way Home"); 
strcpy(movies[4].timing, "9:30 PM"); 
movies[4].price = 250.0; 
movies[4].id = 5; 
memset(movies[4].seats, 0, sizeof(movies[4].seats)); 
} 
// Function to display available movies 
void displayMovies(Movie movies[], int size) { 
printf("\nAvailable Movies:\n"); 
printf("------------------------------------------------\n"); 
printf("ID   Name   Timing    Price\n"); 
printf("------------------------------------------------\n"); 
for (int i = 0; i < size; i++) { 
printf("%-4d %-30s %-10s Rs. %.2f\n", movies[i].id, movies[i].name, movies[i].timing, 
movies[i].price); 
} 
printf("------------------------------------------------\n"); 
} 
// Function to display the seating arrangement 
void displaySeats(int seats[ROWS][COLS]) { 
printf("\nSeat Layout:\n"); 
for (int i = 0; i < ROWS; i++) { 
for (int j = 0; j < COLS; j++) { 
if (seats[i][j] == 0) { 
printf("%2d ", (i * COLS + j + 1)); // Display seat number 
} else { 
printf(" X "); // Booked seat 
} 
}  
printf("\n"); 
} 
} 
// Function to book a seat for a movie 
void bookSeat(Movie *movie) { 
int seatNumber; 
printf("\nCurrent seating arrangement for %s:\n", movie->name); 
displaySeats(movie->seats); 
printf("\nEnter seat number (1-%d): ", ROWS * COLS); 
scanf("%d", &seatNumber); 
if (seatNumber < 1 || seatNumber > ROWS * COLS) { 
printf("Invalid seat selection! Try again.\n"); 
return; 
} 
int row = (seatNumber - 1) / COLS; 
int col = (seatNumber - 1) % COLS; 
if (movie->seats[row][col] == 0) { 
movie->seats[row][col] = 1; 
              
printf("\nSeat booked successfully!\n"); 
printf("Movie: %s\n", movie->name); 
printf("Timing: %s\n", movie->timing); 
printf("Price: Rs. %.2f\n", movie->price); 
printf("Seat: %d\n", seatNumber); 
} else { 
printf("\nSorry, the seat is already booked! Try another seat.\n"); 
} 
} 
// Function to cancel a booked seat for a movie 
void cancelSeat(Movie *movie) { 
int seatNumber; 
printf("\nCurrent seating arrangement for %s:\n", movie->name); 
displaySeats(movie->seats); 
printf("\nEnter seat number (1-%d) to cancel: ", ROWS * COLS); 
scanf("%d", &seatNumber); 
if (seatNumber < 1 || seatNumber > ROWS * COLS) { 
printf("Invalid seat selection! Try again.\n"); 
return;  
} 
int row = (seatNumber - 1) / COLS; 
int col = (seatNumber - 1) % COLS; 
if (movie->seats[row][col] == 1) { 
movie->seats[row][col] = 0; 
printf("\nSeat cancelled successfully!\n"); 
} else { 
printf("\nSorry, the seat is not booked yet!\n"); 
} 
} 
// Function to display the main menu 
void showMenu() { 
printf("\nMovie Booking System Menu:"); 
printf("\n1. Display Movies"); 
printf("\n2. Book a Seat"); 
printf("\n3. Exit"); 
printf("\n4. Cancel a Seat\n"); 
}