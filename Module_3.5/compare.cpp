#include <iostream>
#include <fstream>
#include <sstream>
#include <map>
#include <tuple>
#include <string>

using namespace std;

// Key = (threads, chunkSize)
using Key = pair<int, long long>;

// Value = speedup
using Table = map<Key, double>;

Table readCSV(const string& filename) {
    Table data;
    ifstream file(filename);
    string line;

    // Skip header
    getline(file, line);

    while (getline(file, line)) {
        stringstream ss(line);
        string token;

        int threads;
        long long chunkSize;
        double timeSeq, timePar, speedup;

        getline(ss, token, ','); threads = stoi(token);
        getline(ss, token, ','); chunkSize = stoll(token);
        getline(ss, token, ','); timeSeq = stod(token);
        getline(ss, token, ','); timePar = stod(token);
        getline(ss, token, ','); speedup = stod(token);

        data[{threads, chunkSize}] = speedup;
    }

    return data;
}

int main() {
    string staticFile  = "static.csv";
    string dynamicFile = "dynamic.csv";

    Table stat = readCSV(staticFile);
    Table dyn  = readCSV(dynamicFile);

    int staticWins = 0;
    int dynamicWins = 0;
    int ties = 0;

    cout << "Threads,ChunkSize,StaticSpeedup,DynamicSpeedup,Winner\n";

    for (const auto& [key, staticSpeedup] : stat) {
        if (dyn.count(key) == 0) continue;

        double dynamicSpeedup = dyn[key];
        string winner;

        if (staticSpeedup > dynamicSpeedup) {
            winner = "Static";
            staticWins++;
        } else if (dynamicSpeedup > staticSpeedup) {
            winner = "Dynamic";
            dynamicWins++;
        } else {
            winner = "Tie";
            ties++;
        }

        cout << key.first << ","
             << key.second << ","
             << staticSpeedup << ","
             << dynamicSpeedup << ","
             << winner << "\n";
    }

    cout << "\n===== SUMMARY =====\n";
    cout << "Static wins  : " << staticWins << "\n";
    cout << "Dynamic wins : " << dynamicWins << "\n";
    cout << "Ties         : " << ties << "\n";

    if (staticWins > dynamicWins)
        cout << "Overall winner: STATIC scheduling\n";
    else if (dynamicWins > staticWins)
        cout << "Overall winner: DYNAMIC scheduling\n";
    else
        cout << "Overall result: TIE\n";

    return 0;
}
