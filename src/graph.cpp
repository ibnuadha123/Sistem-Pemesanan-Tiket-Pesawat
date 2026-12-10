#include "graph.h"
#include "ticket.h"
#include <iostream>
#include <vector>
#include <string>
#include <limits>
#include <cctype>
#include <algorithm>

using namespace std;

// Sisi pada adjacency list: indeks kota tujuan dan biayanya.
struct AdjEdge {
    int to;
    long long cost;
};

static const long long INF = numeric_limits<long long>::max() / 4;

// Menghapus spasi di awal/akhir dan mengubah nama kota menjadi huruf kecil.
static string normalizeCity(const string& city) {
    size_t start = 0;
    while (start < city.size() && isspace(static_cast<unsigned char>(city[start]))) {
        start++;
    }

    size_t end = city.size();
    while (end > start && isspace(static_cast<unsigned char>(city[end - 1]))) {
        end--;
    }

    string result = city.substr(start, end - start);
    for (size_t i = 0; i < result.size(); i++) {
        result[i] = static_cast<char>(tolower(static_cast<unsigned char>(result[i])));
    }

    return result;
}

// Mengambil semua kota unik dari data tiket.
static vector<string> getCities() {
    vector<string> cities;

    for (size_t i = 0; i < tickets.size(); i++) {
        string routeCities[2] = {tickets[i].origin, tickets[i].destination};

        for (int j = 0; j < 2; j++) {
            if (normalizeCity(routeCities[j]).empty()) {
                continue;
            }

            bool found = false;
            for (size_t k = 0; k < cities.size(); k++) {
                if (normalizeCity(cities[k]) == normalizeCity(routeCities[j])) {
                    found = true;
                    break;
                }
            }

            if (!found) {
                cities.push_back(routeCities[j]);
            }
        }
    }

    return cities;
}

// Mencari indeks kota di dalam daftar kota.
static int getCityIndex(const vector<string>& cities, const string& city) {
    string target = normalizeCity(city);

    for (size_t i = 0; i < cities.size(); i++) {
        if (normalizeCity(cities[i]) == target) {
            return static_cast<int>(i);
        }
    }

    return -1;
}

// Menyusun adjacency list dari data tiket.
// Setiap tiket menjadi sisi berarah asal -> tujuan dengan bobot harga.
// Jika ada beberapa tiket untuk rute yang sama, dipakai harga termurah.
static vector<vector<AdjEdge> > buildGraph(const vector<string>& cities) {
    vector<vector<AdjEdge> > adj(cities.size());

    for (size_t i = 0; i < tickets.size(); i++) {
        if (tickets[i].price < 0) {
            continue;
        }

        int from = getCityIndex(cities, tickets[i].origin);
        int to = getCityIndex(cities, tickets[i].destination);

        if (from == -1 || to == -1 || from == to) {
            continue;
        }

        bool updated = false;
        for (size_t k = 0; k < adj[from].size(); k++) {
            if (adj[from][k].to == to) {
                if (tickets[i].price < adj[from][k].cost) {
                    adj[from][k].cost = tickets[i].price;
                }
                updated = true;
                break;
            }
        }

        if (!updated) {
            AdjEdge edge;
            edge.to = to;
            edge.cost = tickets[i].price;
            adj[from].push_back(edge);
        }
    }

    return adj;
}

// Algoritma Dijkstra pada adjacency list.
// Pemilihan simpul terdekat memakai pencarian linear, O(V^2 + E).
static void dijkstra(const vector<vector<AdjEdge> >& adj, int source,
                     vector<long long>& distance, vector<int>& previous) {
    int cityCount = static_cast<int>(adj.size());
    distance.assign(cityCount, INF);
    previous.assign(cityCount, -1);
    vector<bool> visited(cityCount, false);

    distance[source] = 0;

    for (int count = 0; count < cityCount; count++) {
        int current = -1;

        // Pilih kota yang belum dikunjungi dengan biaya sementara terkecil.
        for (int i = 0; i < cityCount; i++) {
            if (!visited[i] && distance[i] != INF) {
                if (current == -1 || distance[i] < distance[current]) {
                    current = i;
                }
            }
        }

        // Tidak ada kota lain yang dapat dijangkau.
        if (current == -1) {
            break;
        }

        visited[current] = true;

        // Relaksasi: perbarui biaya menuju kota tetangga.
        for (size_t k = 0; k < adj[current].size(); k++) {
            int next = adj[current][k].to;
            long long newDistance = distance[current] + adj[current][k].cost;

            if (!visited[next] && newDistance < distance[next]) {
                distance[next] = newDistance;
                previous[next] = current;
            }
        }
    }
}

static void setError(string* errorMessage, const string& message) {
    if (errorMessage != nullptr) {
        *errorMessage = message;
    }
}

vector<string> getCityList() {
    return getCities();
}

vector<GraphEdge> getGraphEdges() {
    vector<string> cities = getCities();
    vector<vector<AdjEdge> > adj = buildGraph(cities);
    vector<GraphEdge> edges;

    for (size_t from = 0; from < adj.size(); from++) {
        for (size_t k = 0; k < adj[from].size(); k++) {
            GraphEdge edge;
            edge.from = cities[from];
            edge.to = cities[adj[from][k].to];
            edge.cost = adj[from][k].cost;
            edges.push_back(edge);
        }
    }

    return edges;
}

long long getDirectCost(const string& from, const string& to) {
    vector<string> cities = getCities();
    int source = getCityIndex(cities, from);
    int target = getCityIndex(cities, to);

    if (source == -1 || target == -1) {
        return -1;
    }

    vector<vector<AdjEdge> > adj = buildGraph(cities);
    for (size_t k = 0; k < adj[source].size(); k++) {
        if (adj[source][k].to == target) {
            return adj[source][k].cost;
        }
    }

    return -1;
}

bool shortestPath(const string& from, const string& to,
                  vector<string>& path, long long& totalCost,
                  string* errorMessage) {
    path.clear();
    totalCost = 0;

    vector<string> cities = getCities();
    if (cities.empty()) {
        setError(errorMessage, "Belum ada data tiket untuk membentuk Graph.");
        return false;
    }

    if (normalizeCity(from).empty() || normalizeCity(to).empty()) {
        setError(errorMessage, "Nama kota tidak boleh kosong.");
        return false;
    }

    int source = getCityIndex(cities, from);
    int target = getCityIndex(cities, to);

    if (source == -1) {
        setError(errorMessage, "Kota asal \"" + from + "\" tidak ditemukan dalam data tiket.");
        return false;
    }

    if (target == -1) {
        setError(errorMessage, "Kota tujuan \"" + to + "\" tidak ditemukan dalam data tiket.");
        return false;
    }

    if (source == target) {
        setError(errorMessage, "Kota asal dan kota tujuan sama.");
        return false;
    }

    vector<vector<AdjEdge> > adj = buildGraph(cities);
    vector<long long> distance;
    vector<int> previous;
    dijkstra(adj, source, distance, previous);

    if (distance[target] == INF) {
        setError(errorMessage, "Tidak ditemukan rute dari " + cities[source] +
                               " menuju " + cities[target] + ".");
        return false;
    }

    // Menyusun kembali jalur dari kota tujuan ke kota asal.
    vector<int> indexPath;
    for (int current = target; current != -1; current = previous[current]) {
        indexPath.push_back(current);
    }

    if (indexPath.back() != source) {
        setError(errorMessage, "Rute tidak dapat disusun.");
        return false;
    }

    reverse(indexPath.begin(), indexPath.end());

    for (size_t i = 0; i < indexPath.size(); i++) {
        path.push_back(cities[indexPath[i]]);
    }
    totalCost = distance[target];

    return true;
}

string formatRupiah(long long amount) {
    bool negative = amount < 0;
    string number = to_string(negative ? -amount : amount);

    for (int position = static_cast<int>(number.length()) - 3;
         position > 0; position -= 3) {
        number.insert(static_cast<size_t>(position), ".");
    }

    return negative ? "-Rp " + number : "Rp " + number;
}

// ===== Versi konsol (dipakai menu lama di main.cpp) =====

// Meminta input nama kota dari pengguna.
static bool readCity(const string& prompt, string& city) {
    cout << prompt;

    if (!getline(cin >> ws, city)) {
        cin.clear();
        cout << "Input kota tidak berhasil dibaca.\n";
        return false;
    }

    if (normalizeCity(city).empty()) {
        cout << "Nama kota tidak boleh kosong.\n";
        return false;
    }

    return true;
}

int findCityIndex(const string& city) {
    vector<string> cities = getCities();
    return getCityIndex(cities, city);
}

void findShortestPath() {
    vector<string> cities = getCityList();

    if (cities.empty()) {
        cout << "\nBelum ada data tiket untuk membentuk Graph.\n";
        return;
    }

    cout << "\n========== DAFTAR KOTA ==========" << '\n';
    for (size_t i = 0; i < cities.size(); i++) {
        cout << i + 1 << ". " << cities[i] << '\n';
    }

    string origin, destination;

    if (!readCity("\nMasukkan kota asal: ", origin)) {
        return;
    }

    if (!readCity("Masukkan kota tujuan: ", destination)) {
        return;
    }

    vector<string> path;
    long long totalCost = 0;
    string errorMessage;

    if (!shortestPath(origin, destination, path, totalCost, &errorMessage)) {
        cout << errorMessage << '\n';
        return;
    }

    // Menampilkan hasil rute dan rincian biaya setiap perjalanan.
    cout << "\n========== RUTE DENGAN BIAYA MINIMUM ==========\n";
    cout << "Kota asal   : " << path.front() << '\n';
    cout << "Kota tujuan : " << path.back() << '\n';
    cout << "Rute        : ";

    for (size_t i = 0; i < path.size(); i++) {
        cout << path[i];
        if (i + 1 < path.size()) {
            cout << " -> ";
        }
    }
    cout << '\n';

    cout << "\nRincian biaya perjalanan:\n";
    for (size_t i = 0; i + 1 < path.size(); i++) {
        cout << path[i] << " -> " << path[i + 1]
             << " : " << formatRupiah(getDirectCost(path[i], path[i + 1])) << '\n';
    }

    cout << "\nTotal biaya minimum: " << formatRupiah(totalCost) << '\n';
    cout << "===============================================\n";
}
