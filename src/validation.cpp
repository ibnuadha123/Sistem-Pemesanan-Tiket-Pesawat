#include "validation.h"
#include <cctype>

using namespace std;

// Validasi ID tiket berdasarkan daftar tiket yang tersedia.
bool isValidTicketID(const vector<Ticket>& ticketList, int id) {
    if (id <= 0) {
        return false;
    }

    for (size_t i = 0; i < ticketList.size(); i++) {
        if (ticketList[i].id == id) {
            return true;
        }
    }

    return false;
}

// Validasi jumlah penumpang.
// Minimal 1 orang dan maksimal 10 orang.
bool isValidPassengerCount(int passengerCount) {
    return passengerCount >= 1 && passengerCount <= 10;
}

// Validasi pilihan menu berdasarkan batas minimum dan maksimum.
bool isValidMenuChoice(int choice, int minChoice, int maxChoice) {
    if (minChoice > maxChoice) {
        return false;
    }

    return choice >= minChoice && choice <= maxChoice;
}

// Pesan error ID tiket (kosong jika valid).
string ticketIDError(const vector<Ticket>& ticketList, int id) {
    if (id <= 0) return "ID tiket harus lebih dari 0.";
    if (!isValidTicketID(ticketList, id)) return "ID tiket tidak ditemukan.";
    return "";
}

// Pesan error jumlah penumpang (kosong jika valid).
string passengerCountError(int passengerCount) {
    if (!isValidPassengerCount(passengerCount))
        return "Jumlah penumpang harus 1 sampai 10.";
    return "";
}

// Nama kota: tidak kosong, hanya huruf dan spasi.
bool isValidCityName(const string& city) {
    if (city.empty()) return false;

    bool adaHuruf = false;
    for (size_t i = 0; i < city.size(); i++) {
        unsigned char c = city[i];
        if (isalpha(c)) adaHuruf = true;
        else if (c != ' ') return false;
    }
    return adaHuruf;
}

// Pesan error nama kota (kosong jika valid).
string cityNameError(const string& city) {
    if (city.empty()) return "Nama kota tidak boleh kosong.";
    if (!isValidCityName(city)) return "Nama kota hanya boleh berisi huruf dan spasi.";
    return "";
}