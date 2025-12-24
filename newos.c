#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <stdlib.h>

pthread_mutex_t seat_mutex;

typedef struct {
    int booking_id;
} Booking;

void seat_allocation(int booking_id) {
    printf("[Booking %d] Seat allocation started\n", booking_id);

    volatile long long sum = 0;
    for (long long i = 0; i < 150000000; i++) {
        sum += i;
    }

    printf("[Booking %d] Seat allocation completed\n", booking_id);
}

void* payment_processing(void* arg) {
    Booking* booking = (Booking*)arg;

    printf("[Booking %d] Payment processing started\n", booking->booking_id);
    sleep(2);
    printf("[Booking %d] Payment processing completed\n", booking->booking_id);

    return NULL;
}

void* ticket_confirmation(void* arg) {
    Booking* booking = (Booking*)arg;

    printf("[Booking %d] Ticket confirmation started\n", booking->booking_id);
    sleep(1);
    printf("[Booking %d] Ticket confirmation completed\n", booking->booking_id);

    return NULL;
}

void* booking_handler(void* arg) {
    Booking* booking = (Booking*)arg;

    pthread_mutex_lock(&seat_mutex);
    seat_allocation(booking->booking_id);
    pthread_mutex_unlock(&seat_mutex);

    pthread_t payment_thread;
    pthread_t ticket_thread;

    pthread_create(&payment_thread, NULL, payment_processing, booking);
    pthread_create(&ticket_thread, NULL, ticket_confirmation, booking);

    pthread_join(payment_thread, NULL);
    pthread_join(ticket_thread, NULL);

    printf("[Booking %d] Booking finished successfully\n\n", booking->booking_id);

    return NULL;
}

int main() {
    int total_bookings = 3;

    pthread_t booking_threads[total_bookings];
    Booking bookings[total_bookings];

    pthread_mutex_init(&seat_mutex, NULL);

    for (int i = 0; i < total_bookings; i++) {
        bookings[i].booking_id = i + 1;
        pthread_create(&booking_threads[i], NULL, booking_handler, &bookings[i]);
    }

    for (int i = 0; i < total_bookings; i++) {
        pthread_join(booking_threads[i], NULL);
    }

    pthread_mutex_destroy(&seat_mutex);

    printf("All airline bookings processed successfully\n");

    return 0;
}
