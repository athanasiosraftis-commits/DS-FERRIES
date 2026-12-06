#ifndef TRIP_H
#define TRIP_H

// Μέγιστα όρια 
#define MAX_ROUTES 13
#define MAX_TRIPS 50

// Δομή ημερομηνίας */
typedef struct {
    int day;
    int month;
    int year;
} date;

// Δομή ακτοπλοϊκής διαδρομής 
typedef struct {
    char port_name[20];
    char code[4];
    float deck_cost;
    float air_cost;
    float cabin_cost;
    float car_cost ;
} route;

// Δομή κράτησης ταξιδιού  
typedef struct {
    char trip_id[50];       // Μοναδικό αναγνωριστικό
    char username[20];      // Username πελάτη
    char port_code[4];      // Κωδικός λιμανιού
    date depart_date;       // Ημερομηνία αναχώρησης
    date return_date;       // Ημερομηνία επιστροφής 
    int trip_type;          // 0: μονής, 1: με επιστροφή
    float total_cost;       // Συνολικό κόστος
    char status[20];        // "Εκκρεμεί" ή "Εξοφλημένο"
} booked_trip;


// Σύγκριση δύο ημερομηνιών 
int compare_trips(date d1 , date d2);


// Δημιουργία μοναδικού Trip ID 
void generate_trip_ID(char trip_id[], date d, char port_code[], char username[]);


// Προβολή διαθέσιμων διαδρομών 
void view_routes(route routes[], int route_count);


// Κράτηση νέου ταξιδιού 
void book_trip (int user_index, route routes[], int route_count, booked_trip trips[], int *trip_count, int university_student, char username[]);


// Συγκριση 2 ημερομηνιων 
int compare_dates(date d1, date d2);


// Ευρεση τελευταιας ημερομηνιασ ταξιδιου
int get_last_trip_date(booked_trip trips[], int trip_count, char username[], date *last_date);

#endif