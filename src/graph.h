#ifndef GRAPH_H
#define GRAPH_H

#include <string>
#include <vector>

// Sisi graph: rute langsung termurah dari satu kota ke kota lain.
struct GraphEdge {
    std::string from;
    std::string to;
    long long cost;
};

// ===== Fungsi logika (tanpa cin/cout, dipakai GUI) =====

// Daftar kota unik dari data tiket (simpul graph).
std::vector<std::string> getCityList();

// Daftar sisi berarah dari data tiket; rute ganda memakai harga termurah.
std::vector<GraphEdge> getGraphEdges();

// Dijkstra: mencari rute dengan biaya minimum dari kota asal ke kota tujuan.
// Mengembalikan true jika rute ditemukan; path berisi urutan nama kota.
// Jika gagal (kota tidak ditemukan, asal sama dengan tujuan, tidak ada rute),
// mengembalikan false dan, jika errorMessage tidak null, mengisi alasannya.
bool shortestPath(const std::string& from, const std::string& to,
                  std::vector<std::string>& path, long long& totalCost,
                  std::string* errorMessage = nullptr);

// Biaya rute langsung termurah from -> to, atau -1 jika tidak ada.
long long getDirectCost(const std::string& from, const std::string& to);

// Mengubah angka menjadi format Rupiah, contoh 1250000 menjadi "Rp 1.250.000".
std::string formatRupiah(long long amount);

// ===== Fungsi lama (versi konsol) =====
int findCityIndex(const std::string& city);
void findShortestPath();

#endif
