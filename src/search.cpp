#include "search.h"
#include <algorithm>
#include <cctype>
#include <iomanip>
using namespace std;

static string trim(const string& text) {
    size_t start = 0;
    while (start < text.size() && isspace(static_cast<unsigned char>(text[start]))) {
        start++;
    }

    size_t end = text.size();
    while (end > start && isspace(static_cast<unsigned char>(text[end - 1]))) {
        end--;
    }

    return text.substr(start, end - start);
}

static string toLowerCase(string text) {
    for (size_t i = 0; i < text.size(); i++) {
        text[i] = static_cast<char>(tolower(static_cast<unsigned char>(text[i])));
    }
    return text;
}

static bool sameText(const string& a, const string& b) {
    return toLowerCase(trim(a)) == toLowerCase(trim(b));
}

static bool readCity(const string& prompt, string& city) {
    cout << prompt;
    if (!getline(cin >> ws, city)) {
        cin.clear();
        return false;
    }

    city = trim(city);
    if (city.empty()) {
        cout << "Nama kota tidak boleh kosong.\n";
        return false;
    }

    return true;
}

static void printHeader(const string& title) {
    cout << "\n" << title << "\n";
    cout << left
         << setw(5)  << "ID"
         << setw(12) << "Transport"
         << setw(16) << "Asal"
         << setw(16) << "Tujuan"
         << right << setw(15) << "Harga (Rp)"
         << "   " << left << setw(10) << "Berangkat"
         << '\n';
    cout << string(78, '-') << '\n';
}

static void showResults(const vector<Ticket>& results, const string& title,
                        const string& notFoundMessage) {
    if (results.empty()) {
        cout << "\n" << notFoundMessage << "\n";
        return;
    }

    printHeader(title);
    for (size_t i = 0; i < results.size(); i++) {
        displayTicket(results[i]);
    }
    cout << string(78, '-') << '\n';
    cout << "Ditemukan " << results.size() << " tiket.\n";
}

void searchByOrigin() {
    string origin;
    if (!readCity("Masukkan kota asal: ", origin)) {
        return;
    }

    vector<Ticket> results;
    for (size_t i = 0; i < tickets.size(); i++) {
        if (sameText(tickets[i].origin, origin)) {
            results.push_back(tickets[i]);
        }
    }

    showResults(results,
                "========== HASIL PENCARIAN KOTA ASAL: " + origin + " ==========",
                "Tidak ada tiket dengan kota asal \"" + origin + "\".");
}

void searchByDestination() {
    string destination;
    if (!readCity("Masukkan kota tujuan: ", destination)) {
        return;
    }

    vector<Ticket> results;
    for (size_t i = 0; i < tickets.size(); i++) {
        if (sameText(tickets[i].destination, destination)) {
            results.push_back(tickets[i]);
        }
    }

    showResults(results,
                "========== HASIL PENCARIAN KOTA TUJUAN: " + destination + " ==========",
                "Tidak ada tiket dengan kota tujuan \"" + destination + "\".");
}

void searchByRoute() {
    string origin, destination;
    if (!readCity("Masukkan kota asal: ", origin)) {
        return;
    }
    if (!readCity("Masukkan kota tujuan: ", destination)) {
        return;
    }

    vector<Ticket> results;
    for (size_t i = 0; i < tickets.size(); i++) {
        // Kombinasi rute: asal DAN tujuan harus cocok.
        if (sameText(tickets[i].origin, origin) &&
            sameText(tickets[i].destination, destination)) {
            results.push_back(tickets[i]);
        }
    }

    showResults(results,
                "========== HASIL PENCARIAN RUTE: " + origin + " -> " + destination + " ==========",
                "Tidak ada tiket untuk rute " + origin + " -> " + destination + ".");
}

// ===================== Fungsi untuk GUI =====================

// Kunci pencarian: kota asal, kota tujuan, atau gabungan "asal|tujuan".
static string makeKey(SearchMode mode, const string& origin, const string& destination) {
    if (mode == BY_ORIGIN) {
        return toLowerCase(trim(origin));
    }
    if (mode == BY_DESTINATION) {
        return toLowerCase(trim(destination));
    }
    return toLowerCase(trim(origin)) + "|" + toLowerCase(trim(destination));
}

// Linear Search: periksa data satu per satu dari awal sampai akhir.
vector<Ticket> linearSearch(const vector<Ticket>& data, SearchMode mode,
                            const string& origin, const string& destination,
                            int& comparisons) {
    const string target = makeKey(mode, origin, destination);
    vector<Ticket> results;
    comparisons = 0;

    for (size_t i = 0; i < data.size(); i++) {
        comparisons++;
        if (makeKey(mode, data[i].origin, data[i].destination) == target) {
            results.push_back(data[i]);
        }
    }
    return results;
}

// Binary Search: data diurutkan dulu, lalu rentang pencarian dibagi dua.
// Parameter data berupa salinan, jadi urutan data asli tidak berubah.
vector<Ticket> binarySearch(vector<Ticket> data, SearchMode mode,
                            const string& origin, const string& destination,
                            int& comparisons) {
    sort(data.begin(), data.end(), [mode](const Ticket& a, const Ticket& b) {
        return makeKey(mode, a.origin, a.destination) <
               makeKey(mode, b.origin, b.destination);
    });

    const string target = makeKey(mode, origin, destination);
    comparisons = 0;

    // Cari posisi PERTAMA yang kuncinya tidak lebih kecil dari target.
    size_t left = 0;
    size_t right = data.size();
    while (left < right) {
        size_t mid = left + (right - left) / 2;
        comparisons++;
        if (makeKey(mode, data[mid].origin, data[mid].destination) < target) {
            left = mid + 1;   // buang setengah kiri
        } else {
            right = mid;      // buang setengah kanan
        }
    }

    // Data yang sama letaknya berurutan, ambil semuanya.
    vector<Ticket> results;
    for (size_t i = left; i < data.size(); i++) {
        comparisons++;
        if (makeKey(mode, data[i].origin, data[i].destination) != target) {
            break;
        }
        results.push_back(data[i]);
    }
    return results;
}
