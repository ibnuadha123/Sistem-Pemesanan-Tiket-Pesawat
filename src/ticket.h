#ifndef TICKET_H
#define TICKET_H

#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Ticket {
    int id;
    string transport;
    string origin;
    string destination;
    int price;
    string departure; // Format HH:MM, contoh 07:30
};

// Data tiket digunakan bersama oleh modul lain.
extern vector<Ticket> tickets;

void initTickets();
void displayTicket(const Ticket& ticket);
void displayTickets();
void sortByPrice();
void sortByDeparture();

// ---- Tambahan Ezer: Merge Sort (dipakai GUI, tanpa cin/cout) ----
// Kriteria pengurutan tiket.
enum SortCriteria {
    SORT_BY_ID,
    SORT_BY_PRICE,
    SORT_BY_DEPARTURE
};

// Merge Sort pada vector yang diberikan (stabil, O(n log n)).
// ascending = true  -> kecil ke besar (termurah / paling awal)
// ascending = false -> besar ke kecil (termahal / paling akhir)
void mergeSortTickets(vector<Ticket>& list, SortCriteria criteria, bool ascending = true);

// Mengurutkan vector global `tickets` memakai Merge Sort.
void sortTickets(SortCriteria criteria, bool ascending = true);

#endif
