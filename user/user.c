#include <stdio.h>
#include <string.h>
#include <stdlib.h>  
#include "user.h"

// Ελέγχει αν υπάρχει ήδη το username 
int username_exists(user users[], int user_count, char username[]) {
    for (int i = 0; i < user_count; i++) {
        if (strcmp(users[i].username, username) == 0)
            return 1;
    }
    return 0;
}

// Εγγραφή νέου πελάτη από τον διαχειριστή 
void create_new_client(user users[], int *user_count) {
    if (*user_count >= MAX_USERS) {
        printf("Μέγιστος αριθμός χρηστών.\n");
        return;
    }

    user u;

    printf("Όνομα: ");
    scanf("%s", u.name);

    printf("Επώνυμο: ");
    scanf("%s", u.surname);

    do {
        printf("Ηλικία (>=18): ");
        scanf("%d", &u.age);
    } while (u.age < 18);

    do {
        printf("Αριθμός κάρτας (16 ψηφία): ");
        scanf("%s", u.card_number);
    } while (strlen(u.card_number) != 16);

    do {
        printf("Φοιτητής; (0/1): ");
        scanf("%d", &u.university_student);
    } while (u.university_student != 0 && u.university_student != 1);

    do {
        printf("Username: ");
        scanf("%s", u.username);
    } while (username_exists(users, *user_count, u.username));

    int len;
    do {
        printf("Password (<=7 χαρακτήρες): ");
        scanf("%s", u.password);

        len = 0;
        while (u.password[len] != '\0') {
            len++;
        }

    } while (len > 7);

    users[*user_count] = u;
    (*user_count)++;  

    printf("Η εγγραφή ολοκληρώθηκε επιτυχώς.\n");
    printf("\n");
    printf("Πατηστε enter για συνεχεια...");
    getchar();  // Περιμένει να πατήσεις Enter
    getchar();
}

// Αλλαγή κωδικού πρόσβασης πελάτη 
void change_client_password(user users[], int user_count) {
    char uname[20], new_pass[8];

    printf("Username πελάτη: ");
    scanf("%s", uname);

    for (int i = 0; i < user_count; i++) {
        if (strcmp(users[i].username, uname) == 0) {

            int len;
            do {
                printf("Νέο password (<=7): ");
                scanf("%s", new_pass);

                len = 0;
                while (new_pass[len] != '\0') {
                    len++;
                }

            } while (len > 7);

            strcpy(users[i].password, new_pass);
            printf("Ο κωδικός άλλαξε επιτυχώς.\n");
            printf("\n");
            printf("Πατηστε enter για συνεχεια...");
            getchar();  // Περιμένει να πατήσεις Enter
            getchar();
            printf("\n");
            return;
        }
    }

    printf("Ο χρήστης δεν βρέθηκε.\n");
    printf("Πατηστε enter για συνεχεια...");
    getchar();  // Περιμένει να πατήσεις Enter
    getchar();
    printf("\n");
}

// Έλεγχος login 
int check_login(user users[], int user_count, char username[], char password[]) {
    for (int i = 0; i < user_count; i++) {
        if (strcmp(users[i].username, username) == 0 &&
            strcmp(users[i].password, password) == 0)
            return i;
    }
    return -1;
}

// Πληρωμή κράτησης 
void payment(booked_trip trips[], int trip_count, char username[]) {
    char id[50];
    int found = 0;

    printf("\nΕκκρεμείς κρατήσεις:\n");
    for (int i = 0; i < trip_count; i++) {
        if (strcmp(trips[i].username, username) == 0 &&
            strcmp(trips[i].status, "Εκκρεμεί") == 0) {
            printf("%s | %.2f€\n", trips[i].trip_id, trips[i].total_cost);
            found = 1;
        }
    }

    if (!found) {
        printf("Δεν υπάρχουν εκκρεμείς πληρωμές.\n");
        printf("Πατηστε enter για συνεχεια...");
        getchar();  // Περιμένει να πατήσεις Enter;
        getchar();
        printf("\n");
        return;
    }

    printf("Εισάγετε Trip ID: ");
    scanf("%s", id);

    for (int i = 0; i < trip_count; i++) {
        if (strcmp(trips[i].trip_id, id) == 0) {
            if (strcmp(trips[i].status, "Εξοφλημένο") == 0) {
                printf("Πατηστε enter για συνεχεια...\n");
                getchar();
                getchar();  // Περιμένει να πατήσεις Enter
                printf("\n");
                return;
            }
            strcpy(trips[i].status, "Εξοφλημένο");
            printf("Η πληρωμή ολοκληρώθηκε.\n");
            printf("Πατηστε enter για συνεχεια...");
            getchar();
            getchar();
            printf("\n");
            return;
        }
    }

    printf("Λανθασμένο Trip ID.\n");
    printf("Πατηστε enter για συνεχεια...");
    getchar();  // Περιμένει να πατήσεις Enter
    getchar();
    printf("\n");
}

// Προβολή εξοφλημένων κρατήσεων  
void confirmed_trips(booked_trip trips[], int trip_count, char username[]) {
    char order[5];
    printf("LOW ή HIGH: ");
    scanf("%s", order);

    printf("\nΕξοφλημένες κρατήσεις:\n");
    for (int i = 0; i < trip_count; i++) {
        if (strcmp(trips[i].username, username) == 0 &&
            strcmp(trips[i].status, "Εξοφλημένο") == 0) {
            printf("%s | %02d/%02d/%d | %.2f€\n",
                   trips[i].trip_id,
                   trips[i].depart_date.day,
                   trips[i].depart_date.month,
                   trips[i].depart_date.year,
                   trips[i].total_cost);
        }
    }
    printf("Πατηστε enter για συνεχεια...");
    getchar();  // Περιμένει να πατήσεις Enter
    getchar();
    printf("\n");
}