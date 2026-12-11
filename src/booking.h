#ifndef BOOKING_H
#define BOOKING_H

#include "ticket.h"

// Hasil pemesanan, dipakai GUI untuk menampilkan bukti atau pesan error.
struct BookingResult {
    bool success;
    string errorMessage;
    Ticket ticket;
    int passengers;
    long long total;
};

// Versi GUI: menerima data, mengembalikan hasil (tanpa cin/cout).
BookingResult createBooking(int ticketId, int passengers);

// Versi konsol lama, tetap dipertahankan.
void bookTicket();

#endif