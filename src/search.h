#ifndef SEARCH_H
#define SEARCH_H

#include "ticket.h"

void searchByOrigin();
void searchByDestination();
void searchByRoute();

// ===== Fungsi untuk GUI (tanpa cin/cout) =====
enum SearchMode { BY_ORIGIN, BY_DESTINATION, BY_ROUTE };

// comparisons diisi jumlah pengecekan data (bahan analisis laporan).
vector<Ticket> linearSearch(const vector<Ticket>& data, SearchMode mode,
                            const string& origin, const string& destination,
                            int& comparisons);
vector<Ticket> binarySearch(vector<Ticket> data, SearchMode mode,
                            const string& origin, const string& destination,
                            int& comparisons);

#endif
