#include <stdio.h>
#include <stdlib.h>
#include "reservation.h"

int main() {
    Itinerary itinerary;
    Reservation reservations[MAX_RESERVATIONS];
    int res_count = 0;
    
    load_trips(&itinerary);
    load_res(reservations, &res_count);
    
    printf("=== Reservation System ===\n");
    printf("Loaded: %d trips, %d reservations\n\n", itinerary.count, res_count);
    
    int choice;
    while (1) {
        printf("\n--- MENU ---\n");
        printf("1. Add Trip\n");
        printf("2. View Trips\n");
        printf("3. Delete Trip\n");
        printf("4. Make Reservation\n");
        printf("5. View Reservations\n");
        printf("6. Cancel Reservation\n");
        printf("7. Search Reservation\n");
        printf("8. Show Seats\n");
        printf("9. Occupancy Report\n");
        printf("10. Revenue Report\n");
        printf("0. Exit\n");
        printf("Choice: ");
        
        scanf("%d", &choice);
        getchar();
        
        switch (choice) {
            case 1:
                add_trip(&itinerary);
                break;
            case 2:
                view_trips(&itinerary);
                break;
            case 3:
                delete_trip(&itinerary);
                break;
            case 4:
                make_res(&itinerary, reservations, &res_count);
                break;
            case 5:
                view_res(reservations, res_count);
                break;
            case 6:
                cancel_res(reservations, &res_count, &itinerary);
                break;
            case 7:
                search_res(reservations, res_count);
                break;
            case 8: {
                printf("Trip ID: ");
                int id;
                scanf("%d", &id);
                getchar();
                for (int i = 0; i < itinerary.count; i++) {
                    if (itinerary.trips[i].trip_id == id) {
                        show_seats(&itinerary.trips[i]);
                        break;
                    }
                }
                break;
            }
            case 9:
                occupancy_report(&itinerary);
                break;
            case 10:
                revenue_report(reservations, res_count);
                break;
            case 0:
                printf("Goodbye!\n");
                return 0;
            default:
                printf("Invalid\n");
        }
    }
    
    return 0;
}
