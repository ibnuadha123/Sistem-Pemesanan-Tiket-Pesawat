#include "ticket.h"
#include <iomanip>

using namespace std;

// Data tiket digunakan bersama oleh modul searching, booking, dan graph.
vector<Ticket> tickets;

void initTickets() {
    // Menghindari data terduplikasi jika fungsi dipanggil lebih dari sekali.
    tickets.clear();

    // Data simulasi tiket pesawat dan kereta (30 tiket, bukan harga aktual).
    tickets.push_back({1, "Pesawat", "Medan", "Jakarta", 1250000, "07:30"});
    tickets.push_back({2, "Pesawat", "Medan", "Surabaya", 1450000, "09:15"});
    tickets.push_back({3, "Pesawat", "Jakarta", "Bali", 1100000, "06:45"});
    tickets.push_back({4, "Pesawat", "Medan", "Bali", 1750000, "13:20"});
    tickets.push_back({5, "Kereta", "Jakarta", "Bandung", 150000, "08:00"});
    tickets.push_back({6, "Kereta", "Bandung", "Yogyakarta", 280000, "10:30"});
    tickets.push_back({7, "Kereta", "Jakarta", "Surabaya", 450000, "15:10"});
    tickets.push_back({8, "Pesawat", "Surabaya", "Makassar", 1350000, "11:00"});
    tickets.push_back({9, "Pesawat", "Bali", "Lombok", 650000, "05:50"});
    tickets.push_back({10, "Kereta", "Yogyakarta", "Jakarta", 320000, "16:25"});
    tickets.push_back({11, "Pesawat", "Jakarta", "Medan", 1300000, "12:40"});
    tickets.push_back({12, "Pesawat", "Surabaya", "Medan", 1500000, "18:05"});
    tickets.push_back({13, "Pesawat", "Bali", "Jakarta", 1150000, "14:10"});
    tickets.push_back({14, "Pesawat", "Jakarta", "Makassar", 1600000, "08:45"});
    tickets.push_back({15, "Pesawat", "Makassar", "Surabaya", 1380000, "17:30"});
    tickets.push_back({16, "Pesawat", "Bali", "Medan", 1800000, "20:15"});
    tickets.push_back({17, "Pesawat", "Lombok", "Bali", 620000, "09:55"});
    tickets.push_back({18, "Pesawat", "Jakarta", "Yogyakarta", 780000, "06:20"});
    tickets.push_back({19, "Pesawat", "Yogyakarta", "Bali", 890000, "13:50"});
    tickets.push_back({20, "Pesawat", "Makassar", "Bali", 1250000, "10:10"});
    tickets.push_back({21, "Kereta", "Bandung", "Jakarta", 160000, "09:30"});
    tickets.push_back({22, "Kereta", "Surabaya", "Jakarta", 470000, "19:00"});
    tickets.push_back({23, "Kereta", "Yogyakarta", "Bandung", 290000, "07:15"});
    tickets.push_back({24, "Kereta", "Surabaya", "Yogyakarta", 240000, "12:00"});
    tickets.push_back({25, "Kereta", "Yogyakarta", "Surabaya", 250000, "14:45"});
    tickets.push_back({26, "Kereta", "Jakarta", "Yogyakarta", 330000, "21:20"});
    tickets.push_back({27, "Kereta", "Bandung", "Surabaya", 410000, "05:40"});
    tickets.push_back({28, "Pesawat", "Medan", "Makassar", 1900000, "15:35"});
    tickets.push_back({29, "Pesawat", "Surabaya", "Bali", 700000, "16:50"});
    tickets.push_back({30, "Pesawat", "Lombok", "Jakarta", 1450000, "11:25"});
}

void displayTicket(const Ticket& ticket) {
    cout << left
         << setw(5)  << ticket.id
         << setw(12) << ticket.transport
         << setw(16) << ticket.origin
         << setw(16) << ticket.destination
         << right << setw(15) << ticket.price
         << "   " << left << setw(10) << ticket.departure
         << '\n';
}

void displayTickets() {
    if (tickets.empty()) {
        cout << "\nBelum ada data tiket yang tersedia.\n";
        return;
    }

    cout << "\n============================== DAFTAR TIKET ==============================\n";
    cout << left
         << setw(5)  << "ID"
         << setw(12) << "Transport"
         << setw(16) << "Asal"
         << setw(16) << "Tujuan"
         << right << setw(15) << "Harga (Rp)"
         << "   " << left << setw(10) << "Berangkat"
         << '\n';
    cout << string(78, '-') << '\n';

    for (const Ticket& ticket : tickets) {
        displayTicket(ticket);
    }

    cout << string(78, '-') << '\n';
}

void sortByPrice() {
    // Selection Sort: pilih harga terkecil dari bagian yang belum terurut.
    for (size_t i = 0; i < tickets.size(); i++) {
        size_t minIndex = i;

        for (size_t j = i + 1; j < tickets.size(); j++) {
            if (tickets[j].price < tickets[minIndex].price) {
                minIndex = j;
            }
        }

        if (minIndex != i) {
            Ticket temp = tickets[i];
            tickets[i] = tickets[minIndex];
            tickets[minIndex] = temp;
        }
    }

    cout << "\nTiket berhasil diurutkan berdasarkan harga termurah.\n";
}

void sortByDeparture() {
    // Selection Sort: format HH:MM dua digit dapat dibandingkan secara leksikografis.
    for (size_t i = 0; i < tickets.size(); i++) {
        size_t earliestIndex = i;

        for (size_t j = i + 1; j < tickets.size(); j++) {
            if (tickets[j].departure < tickets[earliestIndex].departure) {
                earliestIndex = j;
            }
        }

        if (earliestIndex != i) {
            Ticket temp = tickets[i];
            tickets[i] = tickets[earliestIndex];
            tickets[earliestIndex] = temp;
        }
    }

    cout << "\nTiket berhasil diurutkan berdasarkan waktu keberangkatan paling awal.\n";
}

// true jika tiket a harus berada SEBELUM tiket b pada hasil urutan.
static bool ticketComesBefore(const Ticket& a, const Ticket& b,
                              SortCriteria criteria, bool ascending) {
    switch (criteria) {
        case SORT_BY_PRICE:
            return ascending ? (a.price < b.price) : (a.price > b.price);
        case SORT_BY_DEPARTURE:
            // Format HH:MM dua digit dapat dibandingkan secara leksikografis.
            return ascending ? (a.departure < b.departure) : (a.departure > b.departure);
        case SORT_BY_ID:
        default:
            return ascending ? (a.id < b.id) : (a.id > b.id);
    }
}

// Menggabungkan dua bagian terurut: [left..mid] dan [mid+1..right].
static void mergeTickets(vector<Ticket>& list, vector<Ticket>& buffer,
                         int left, int mid, int right,
                         SortCriteria criteria, bool ascending) {
    int i = left;      // penunjuk bagian kiri
    int j = mid + 1;   // penunjuk bagian kanan
    int k = left;      // penunjuk buffer

    while (i <= mid && j <= right) {
        // Ambil dari kanan hanya jika benar-benar harus lebih dulu (menjaga kestabilan).
        if (ticketComesBefore(list[j], list[i], criteria, ascending)) {
            buffer[k++] = list[j++];
        } else {
            buffer[k++] = list[i++];
        }
    }
    while (i <= mid) {
        buffer[k++] = list[i++];
    }
    while (j <= right) {
        buffer[k++] = list[j++];
    }
    for (int x = left; x <= right; x++) {
        list[x] = buffer[x];
    }
}

static void mergeSortRange(vector<Ticket>& list, vector<Ticket>& buffer,
                           int left, int right,
                           SortCriteria criteria, bool ascending) {
    if (left >= right) {
        return; // basis rekursi: 0 atau 1 elemen sudah terurut
    }

    int mid = left + (right - left) / 2;
    mergeSortRange(list, buffer, left, mid, criteria, ascending);       // bagi kiri
    mergeSortRange(list, buffer, mid + 1, right, criteria, ascending);  // bagi kanan
    mergeTickets(list, buffer, left, mid, right, criteria, ascending);  // gabung
}

void mergeSortTickets(vector<Ticket>& list, SortCriteria criteria, bool ascending) {
    if (list.size() < 2) {
        return;
    }
    vector<Ticket> buffer(list.size());
    mergeSortRange(list, buffer, 0, static_cast<int>(list.size()) - 1, criteria, ascending);
}

void sortTickets(SortCriteria criteria, bool ascending) {
    mergeSortTickets(tickets, criteria, ascending);
}
