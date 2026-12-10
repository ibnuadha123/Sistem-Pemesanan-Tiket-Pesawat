#ifndef VALIDATION_H
#define VALIDATION_H

#include <string>
#include <vector>
#include "ticket.h"

bool isValidTicketID(const vector<Ticket>& ticketList, int id);
bool isValidPassengerCount(int passengerCount);
bool isValidMenuChoice(int choice, int minChoice, int maxChoice);

// Mengembalikan string kosong jika valid, selain itu pesan error untuk GUI.
string ticketIDError(const vector<Ticket>& ticketList, int id);
string passengerCountError(int passengerCount);

// Validasi nama kota: tidak kosong, hanya huruf dan spasi.
bool isValidCityName(const string& city);
string cityNameError(const string& city);

#endif