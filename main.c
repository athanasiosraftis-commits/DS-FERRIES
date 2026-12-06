#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "user/user.h"
#include "trip/trip.h"


int main() {

    // Πίνακες δεδομένων 
    user users[MAX_USERS];
    booked_trip trips[MAX_TRIPS];
    route routes[MAX_ROUTES];

    int user_count = 0;
    int trip_count = 0;

    // Αρχικοποίηση διαδρομών 
    routes[0]  = (route){"Kos", "KOS", 60, 80, 120, 100};
    routes[1]  = (route){"Rodos", "RHO", 80, 100, 140, 100};
    routes[2]  = (route){"Kalymnos", "KAL", 60, 80, 120, 100};
    routes[3]  = (route){"Patmos", "PAT", 55, 75, 115, 100};
    routes[4]  = (route){"Astypalaia", "AST", 50, 70, 110, 100};
    routes[5]  = (route){"Kasos", "KAS", 65, 85, 125, 100};
    routes[6]  = (route){"Kastelorizo", "KST", 100, 120, 160, 120};
    routes[7]  = (route){"Leros", "LER", 60, 80, 120, 100};
    routes[8]  = (route){"Karpathos", "KAR", 70, 90, 130, 100};
    routes[9]  = (route){"Symi", "SYM", 80, 100, 140, 120};
    routes[10] = (route){"Xalki", "XAL", 70, 90, 130, 100};
    routes[11] = (route){"Tilos", "TIL", 75, 95, 135, 100};
    routes[12] = (route){"Pserimos", "PSE", 60, 80, 120, 100};

    int choice;

    // Αρχικη οθονη 
    do {
        system("clear");

        printf("=== DS Ferries Booking System ===\n");
        printf("1. Login\n");
        printf("2. Exit\n");
        printf("Επιλογή: ");
        scanf("%d", &choice);

        if (choice == 1) { //login 
            char username[20], password[20];
            int attempts = 0;

            while (attempts < 3) {
                printf("\nUsername: ");
                scanf("%s", username);
                printf("Password: ");
                scanf("%s", password);

                // Admin login 
                if (strcmp(username, "admin") == 0 && strcmp(password, "admin123") == 0) {

                    int admin_choice;
                    do {
                        system("clear");
                        printf("\n");
                        printf("=== Administration Dashboard ===\n");
                        printf("1. Register Client\n");
                        printf("2. Change Client Password\n");
                        printf("3. Logout\n");
                        printf("Επιλογή: ");
                        scanf("%d", &admin_choice);

                        switch (admin_choice) {
                            case 1: // register client 
                                create_new_client(users, &user_count);
                                break;
                            case 2:  //change client password
                                change_client_password(users, user_count);
                                break;
                            case 3:  //logout 
                                printf("Logout...\n");
                                break;
                            default:
                                printf("Μη έγκυρη επιλογή.\n");
                        }
                    } while (admin_choice != 3);

                    break;
                }

                // Client login 
                int user_index = check_login(users, user_count, username, password);
                if (user_index != -1) {

                    int client_choice;
                    do {
                        system("clear");
                        printf("=== Client Dashboard ===\n");
                        printf("1. View Available Routes\n");
                        printf("2. Book Trip\n");
                        printf("3. Payment\n");
                        printf("4. Confirmed Trips\n");
                        printf("5. Logout\n");
                        printf("Επιλογή: ");
                        scanf("%d", &client_choice);

                        switch (client_choice) {
                            case 1: // view availabke routes 
                                view_routes(routes, MAX_ROUTES);
                                break;

                            case 2: // book trip 
                                book_trip(
                                    user_index,
                                    routes,
                                    MAX_ROUTES,
                                    trips,
                                    &trip_count,
                                    users[user_index].university_student,
                                    users[user_index].username
                                );
                                break;

                            case 3: // payment 
                                payment(trips, trip_count, users[user_index].username);
                                break;

                            case 4:  //confirmed trips 
                                confirmed_trips(trips, trip_count, users[user_index].username);
                                break;

                            case 5: //logout 
                                printf("Logout...\n");
                                break;

                            default:
                                printf("Μη έγκυρη επιλογή.\n");
                        }

                    } while (client_choice != 5);

                    break;
                }

                // Λαθος στοιχεια 
                attempts++;
                printf("Λάθος στοιχεία (%d/3).\n", attempts);
            }
        }

    } while (choice != 2); 

    printf("Έξοδος από το σύστημα.\n");
    return 0;
}