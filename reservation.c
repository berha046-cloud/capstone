#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "reservation.h"

static int trip_id_counter = 1;
static int res_id_counter = 1;

// TRIP FUNCTIONS
void add_trip(Itinerary *it) {
    if (it->count >= MAX_TRIPS) {
        printf("Max trips reached\n");
        return;
    }
    
    Trip *t = &it->trips[it->count];
    t->trip_id = trip_id_counter++;
    
    printf("Type (0=Bus, 1=Train, 2=Plane): ");
    int type;
    scanf("%d", &type);
    getchar();
    t->type = type;
    
    printf("From: ");
    fgets(t->from, 30, stdin);
    t->from[strcspn(t->from, "\n")] = 0;
    
    printf("To: ");
    fgets(t->to, 30, stdin);
    t->to[strcspn(t->to, "\n")] = 0;
    
    printf("Price: $");
    scanf("%f", &t->price);
    
    printf("Total Seats: ");
    scanf("%d", &t->total_seats);
    getchar();
    
    if (t->total_seats > MAX_SEATS) t->total_seats = MAX_SEATS;
    t->available = t->total_seats;
    
    for (int i = 0; i < t->total_seats; i++) {
        t->seats[i].seat_num = i + 1;
        t->seats[i].status = AVAILABLE;
        memset(t->seats[i].passenger, 0, 50);
    }
    
    it->count++;
    printf("Trip added! ID: %d\n", t->trip_id);
    save_trips(it);
}

void view_trips(Itinerary *it) {
    if (it->count == 0) {
        printf("No trips\n");
        return;
    }
    printf("\n=== TRIPS ===\n");
    for (int i = 0; i < it->count; i++) {
        Trip *t = &it->trips[i];
        printf("ID: %d | %s -> %s | $%.2f | %d/%d seats\n",
               t->trip_id, t->from, t->to, t->price, t->available, t->total_seats);
    }
}

void delete_trip(Itinerary *it) {
    printf("Trip ID: ");
    int id;
    scanf("%d", &id);
    getchar();
    
    for (int i = 0; i < it->count; i++) {
        if (it->trips[i].trip_id == id) {
            for (int j = i; j < it->count - 1; j++)
                it->trips[j] = it->trips[j + 1];
            it->count--;
            printf("Trip deleted\n");
            save_trips(it);
            return;
        }
    }
    printf("Not found\n");
}

// SEAT FUNCTIONS
void show_seats(Trip *t) {
    printf("\n--- SEATS (Trip %d) ---\n", t->trip_id);
    for (int i = 0; i < t->total_seats; i++) {
        if (t->seats[i].status == AVAILABLE)
            printf("[%2d:O] ", t->seats[i].seat_num);
        else
            printf("[%2d:X] ", t->seats[i].seat_num);
        
        if ((i + 1) % 6 == 0) printf("\n");
    }
    printf("\nO=Open, X=Taken\n");
}

int book_seat(Trip *t, int seat, const char *name) {
    if (seat < 1 || seat > t->total_seats) return 0;
    if (t->seats[seat - 1].status != AVAILABLE) return 0;
    
    t->seats[seat - 1].status = BOOKED;
    strcpy(t->seats[seat - 1].passenger, name);
    t->available--;
    return 1;
}

int free_seat(Trip *t, int seat) {
    if (seat < 1 || seat > t->total_seats) return 0;
    t->seats[seat - 1].status = AVAILABLE;
    memset(t->seats[seat - 1].passenger, 0, 50);
    t->available++;
    return 1;
}

// RESERVATION FUNCTIONS
void make_res(Itinerary *it, Reservation *res, int *cnt) {
    if (*cnt >= MAX_RESERVATIONS) {
        printf("Limit reached\n");
        return;
    }
    
    view_trips(it);
    printf("Trip ID: ");
    int trip_id;
    scanf("%d", &trip_id);
    getchar();
    
    Trip *t = NULL;
    for (int i = 0; i < it->count; i++) {
        if (it->trips[i].trip_id == trip_id) {
            t = &it->trips[i];
            break;
        }
    }
    
    if (!t) {
        printf("Not found\n");
        return;
    }
    
    if (t->available == 0) {
        printf("No seats available\n");
        return;
    }
    
    show_seats(t);
    printf("Seat #: ");
    int seat;
    scanf("%d", &seat);
    getchar();
    
    printf("Name: ");
    char name[50];
    fgets(name, 50, stdin);
    name[strcspn(name, "\n")] = 0;
    
    if (!book_seat(t, seat, name)) {
        printf("Seat unavailable\n");
        return;
    }
    
    Reservation *r = &res[*cnt];
    r->res_id = res_id_counter++;
    r->trip_id = trip_id;
    strcpy(r->passenger, name);
    r->seat = seat;
    r->status = CONFIRMED;
    r->cost = t->price;
    
    (*cnt)++;
    printf("Booked! Reservation ID: %d\n", r->res_id);
    save_res(res, *cnt);
    save_trips(it);
}

void view_res(Reservation *res, int cnt) {
    if (cnt == 0) {
        printf("No reservations\n");
        return;
    }
    printf("\n=== RESERVATIONS ===\n");
    for (int i = 0; i < cnt; i++) {
        printf("ID: %d | %s | Trip: %d | Seat: %d | $%.2f\n",
               res[i].res_id, res[i].passenger, res[i].trip_id,
               res[i].seat, res[i].cost);
    }
}

void cancel_res(Reservation *res, int *cnt, Itinerary *it) {
    printf("Reservation ID: ");
    int id;
    scanf("%d", &id);
    getchar();
    
    for (int i = 0; i < *cnt; i++) {
        if (res[i].res_id == id) {
            // Find trip and free seat
            for (int j = 0; j < it->count; j++) {
                if (it->trips[j].trip_id == res[i].trip_id) {
                    free_seat(&it->trips[j], res[i].seat);
                    break;
                }
            }
            res[i].status = CANCELLED;
            printf("Cancelled\n");
            save_res(res, *cnt);
            save_trips(it);
            return;
        }
    }
    printf("Not found\n");
}

void search_res(Reservation *res, int cnt) {
    printf("Passenger name: ");
    char name[50];
    fgets(name, 50, stdin);
    name[strcspn(name, "\n")] = 0;
    
    int found = 0;
    for (int i = 0; i < cnt; i++) {
        if (strstr(res[i].passenger, name)) {
            printf("ID: %d | Trip: %d | Seat: %d | Status: %s\n",
                   res[i].res_id, res[i].trip_id, res[i].seat,
                   res[i].status == CONFIRMED ? "Confirmed" : "Cancelled");
            found = 1;
        }
    }
    if (!found) printf("Not found\n");
}

// FILE I/O
void save_trips(Itinerary *it) {
    FILE *f = fopen("trips.dat", "wb");
    if (!f) return;
    fwrite(&it->count, sizeof(int), 1, f);
    fwrite(it->trips, sizeof(Trip), it->count, f);
    fclose(f);
}

void load_trips(Itinerary *it) {
    FILE *f = fopen("trips.dat", "rb");
    if (!f) {
        it->count = 0;
        return;
    }
    fread(&it->count, sizeof(int), 1, f);
    fread(it->trips, sizeof(Trip), it->count, f);
    fclose(f);
}

void save_res(Reservation *res, int cnt) {
    FILE *f = fopen("reservations.dat", "wb");
    if (!f) return;
    fwrite(&cnt, sizeof(int), 1, f);
    fwrite(res, sizeof(Reservation), cnt, f);
    fclose(f);
}

void load_res(Reservation *res, int *cnt) {
    FILE *f = fopen("reservations.dat", "rb");
    if (!f) {
        *cnt = 0;
        return;
    }
    fread(cnt, sizeof(int), 1, f);
    fread(res, sizeof(Reservation), *cnt, f);
    fclose(f);
}

// REPORTS
void occupancy_report(Itinerary *it) {
    printf("\n=== OCCUPANCY ===\n");
    for (int i = 0; i < it->count; i++) {
        Trip *t = &it->trips[i];
        int booked = t->total_seats - t->available;
        float occ = (booked * 100.0) / t->total_seats;
        printf("Trip %d: %.1f%% (%d/%d)\n", t->trip_id, occ, booked, t->total_seats);
    }
}

void revenue_report(Reservation *res, int cnt) {
    printf("\n=== REVENUE ===\n");
    float total = 0;
    int confirmed = 0;
    
    for (int i = 0; i < cnt; i++) {
        if (res[i].status == CONFIRMED) {
            total += res[i].cost;
            confirmed++;
        }
    }
    
    printf("Confirmed: %d\n", confirmed);
    printf("Total: $%.2f\n", total);
    printf("Average: $%.2f\n", confirmed > 0 ? total / confirmed : 0);
}
