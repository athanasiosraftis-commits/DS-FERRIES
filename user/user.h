#ifndef USER_H
#define USER_H

#include "../trip/trip.h"

#define MAX_USERS 30

// Δομή χρήστη */
typedef struct {
    char name[30];
    char surname[30];
    int age;
    char card_number[17];
    int university_student; // 0: όχι, 1: ναι
    char username[20];
    char password[8];
} user;

// Έλεγχος ύπαρξης username 
int username_exists(user users[], int user_count, char username[]);

// Δημιουργία νέου πελάτη 
void create_new_client(user users[], int *user_count);

// Αλλαγή κωδικού πελάτη 
void change_client_password(user users[], int user_count);

// Έλεγχος στοιχείων σύνδεσης 
int check_login(user users[], int user_count, char username[], char password[]);

// Πληρωμή κράτησης 
void payment(booked_trip trips[], int trip_count, char username[]);

// Εμφάνιση εξοφλημένων κρατήσεων 
void confirmed_trips(booked_trip trips[], int trip_count, char username[]);

#endif