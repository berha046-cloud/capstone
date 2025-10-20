#ifndef RESERVATION_H
#define RESERVATION_H

#include <time.h>

#define MAX_TRIPS 50
#define MAX_SEATS 30
#define MAX_RESERVATIONS 500
#define MAX_WAITLIST 50

typedef enum { BUS, TRAIN, PLANE } TransportType;
typedef enum { AVAILABLE, BOOKED, HELD } SeatStatus;
typedef enum { CONFIRMED, CANCELLED } ResStatus;

typedef struct {
    int seat_num;
    SeatStatus status;
    char passenger[50];
} Seat;

typedef struct {
    int trip_id;
    TransportType type;
    char from[30], to[30];
    float price;
    int total_seats, available;
    Seat seats[MAX_SEATS];
} Trip;

typedef struct {
    int res_id;
    int trip_id;
    char passenger[50];
    int seat;
    ResStatus status;
    float cost;
} Reservation;

typedef struct {
    Trip trips[MAX_TRIPS];
    int count;
} Itinerary;

// Trip functions
void add_trip(Itinerary *it);
void view_trips(Itinerary *it);
void delete_trip(Itinerary *it);

// Reservation functions
void make_res(Itinerary *it, Reservation *res, int *cnt);
void view_res(Reservation *res, int cnt);
void cancel_res(Reservation *res, int *cnt, Itinerary *it);
void search_res(Reservation *res, int cnt);

// Seat functions
void show_seats(Trip *t);
int book_seat(Trip *t, int seat, const char *name);
int free_seat(Trip *t, int seat);

// File I/O
void save_trips(Itinerary *it);
void load_trips(Itinerary *it);
void save_res(Reservation *res, int cnt);
void load_res(Reservation *res, int *cnt);

// Reports
void occupancy_report(Itinerary *it);
void revenue_report(Reservation *res, int cnt);

#endif
