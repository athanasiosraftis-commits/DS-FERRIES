#include <stdio.h>
#include <string.h>
#include <stdlib.h>  
#include "trip.h"

// Συγκρίνει δύο ημερομηνίες 
int compare_trips(date d1, date d2) {
    if (d1.year != d2.year) return d1.year - d2.year;
    if (d1.month != d2.month) return d1.month - d2.month;
    return d1.day - d2.day;
}

// Δημιουργεί το μοναδικό αναγνωριστικό ταξιδιού 
void generate_trip_ID(char trip_id[], date d, char port_code[], char username[]) {
    int i = 0;   // δείκτης για το trip_id
    int j;

    // day (2 ψηφία)
    trip_id[i++] = (d.day / 10) + '0';
    trip_id[i++] = (d.day % 10) + '0';

    // month (2 ψηφία)
    trip_id[i++] = (d.month / 10) + '0';
    trip_id[i++] = (d.month % 10) + '0';

    // year (υποθέτουμε 4 ψηφία)
    trip_id[i++] = (d.year / 1000) % 10 + '0';
    trip_id[i++] = (d.year / 100) % 10 + '0';
    trip_id[i++] = (d.year / 10) % 10 + '0';
    trip_id[i++] = (d.year % 10) + '0';

    // port_code
    for (j = 0; port_code[j] != '\0'; j++) {
        trip_id[i++] = port_code[j];
    }

    // '-'
    trip_id[i++] = '-';

    // username
    for (j = 0; username[j] != '\0'; j++) {
        trip_id[i++] = username[j];
    }

    // τέλος string
    trip_id[i] = '\0';
}

// Εμφάνιση όλων των διαθέσιμων διαδρομών 
void view_routes(route routes[], int route_count) {
    printf("\nΔιαθέσιμες Διαδρομές:\n\n");
    for (int i = 0; i < route_count; i++) {
        printf("%s (%s)\n", routes[i].port_name, routes[i].code);
        printf("Κατάστρωμα: %.2f€ | Αεροπορικό: %.2f€ | Καμπίνα: %.2f€ | Αυτοκίνητο: %.2f€\n\n",
               routes[i].deck_cost,
               routes[i].air_cost,
               routes[i].cabin_cost,
               routes[i].car_cost);
        printf("\n");
    }
    printf("Πατηστε enter για συνεχεια...");
    getchar();  // Περιμένει να πατήσεις Enter;
    getchar();
    printf("\n");
    
}

// Διαδικασία κράτησης εισιτηρίου 
void book_trip(int user_index, route routes[], int route_count,booked_trip trips[], int *trip_count,int university_student, char username[]) {
    
    booked_trip t;
    int seat_type, car, round;
    int i;

    // Εισαγωγή ημερομηνίας αναχώρησης 
    printf("Ημερομηνία αναχώρησης (dd mm yyyy): ");
    scanf("%d %d %d", &t.depart_date.day, &t.depart_date.month, &t.depart_date.year);
    
    // Ελεγχος εγκυρης ημερομηνιας
    date last_date;
    if (get_last_trip_date(trips, *trip_count, username, &last_date)) {
        if (compare_dates(t.depart_date, last_date) <= 0) {
            printf("Σφάλμα: Η ημερομηνία αναχώρησης πρέπει να είναι μετά τις %02d/%02d/%d\n",
                last_date.day, last_date.month, last_date.year);
                printf("\n");
                printf("Πατηστε enter για συνεχεια...");
                getchar();  // Περιμένει να πατήσεις Enter;
                getchar();
                printf("\n");
            return;
        }
    }

    // Επιλογή προορισμού 
    printf("Κωδικός λιμανιού: ");
    scanf("%s", t.port_code);

    // Έλεγχος εγκυρότητας λιμανιού 
    for (i = 0; i < route_count; i++) {
        if (strcmp(routes[i].code, t.port_code) == 0)
            break;
    }

    if (i == route_count) {
        printf("Μη έγκυρος προορισμός.\n");
        printf("Πατηστε enter για συνεχεια...");
        getchar();  // Περιμένει να πατήσεις Enter;
        getchar();
        printf("\n");
        return;
    }

    // Επιλογή τύπου θέσης 
    printf("Τύπος θέσης (0: Κατάστρωμα, 1: Αεροπορικό, 2: Καμπίνα): ");
    scanf("%d", &seat_type);
    
    // Επιλογη κοστουσ θεσης
    float base_cost;

    if (seat_type == 0) {
        base_cost = routes[i].deck_cost;
    }
    else if (seat_type == 1) {
        base_cost = routes[i].air_cost;
    }
    else {
        base_cost = routes[i].cabin_cost;
    }


    // Επιλογή μεταφοράς αυτοκινήτου 
    printf("Μεταφορά αυτοκινήτου; (0/1): ");
    scanf("%d", &car);
    if (car) base_cost += routes[i].car_cost;

    // Επιλογή επιστροφής 
    printf("Με επιστροφή; (0/1): ");
    scanf("%d", &round);

    float return_cost = 0;
    if (round) {
        printf("Ημερομηνία επιστροφής (dd mm yyyy): ");
        scanf("%d %d %d", &t.return_date.day, &t.return_date.month, &t.return_date.year);
        return_cost = 0.75 * base_cost;
    }

    // Υπολογισμός συνολικού κόστους 
    t.total_cost = base_cost + return_cost;
    if (university_student)
        t.total_cost /= 2;

    // Συμπλήρωση στοιχείων κράτησης 
    strcpy(t.username, username);
    t.trip_type = round;
    strcpy(t.status, "Εκκρεμεί");

    generate_trip_ID(t.trip_id, t.depart_date, t.port_code, username);

    // Αποθήκευση κράτησης 
    trips[*trip_count] = t;
    (*trip_count)++;

    printf("Κράτηση επιτυχής. Συνολικό κόστος: %.2f€\n", t.total_cost);
    printf("Πατηστε enter για συνεχεια...");
    getchar();  // Περιμένει να πατήσεις Enter
    getchar();
    printf("\n");
}



// Συγκριση δυο κλεισμενων ημερομηνιων 
int compare_dates(date d1, date d2) {
    if (d1.year != d2.year) return d1.year - d2.year;
    if (d1.month != d2.month) return d1.month - d2.month;
    return d1.day - d2.day;
}
    

// Ευρεση πιο προσφατης ημερομηνιας ταξιδιου
int get_last_trip_date(booked_trip trips[], int trip_count, char username[], date *last_date) {
    int i;
    int found = 0;

    for (i = 0; i < trip_count; i++) {

        if (strcmp(trips[i].username, username) == 0) {

            if (found == 0) {
                if (trips[i].trip_type == 1)
                    *last_date = trips[i].return_date;
                else
                    *last_date = trips[i].depart_date;

                found = 1;
            }
            else {
                date temp;

                if (trips[i].trip_type == 1)
                    temp = trips[i].return_date;
                else
                    temp = trips[i].depart_date;

                if (compare_dates(temp, *last_date) > 0)
                    *last_date = temp;
            }
        }
    }
    return found;
   } 

    