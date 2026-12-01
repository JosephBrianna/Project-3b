#include <iostream>
#include <vector>
#include <string>
#include <random>
#include <chrono>
#include <iomanip>
#include <utility>
#include <limits>

using namespace std;

struct Player {
    int id;
    string name;
    int score;
};

// Higher score ranks first. For ties, lower player ID ranks first.
bool ranksBefore(const Player& a, const Player& b) {
    if (a.score != b.score) return a.score > b.score;
    return a.id < b.id;
}

// TEAMMATE 1: Data generation and user interface.
vector<Player> generatePlayers(int count) {
    mt19937 generator(42); // Fixed seed: same demonstration data every run.
    uniform_int_distribution<int> scoreDistribution(0, 10000);
    vector<Player> players;
    players.reserve(count);

    for (int id = 1; id <= count; ++id) {
        players.push_back({id, "Player_" + to_string(id), scoreDistribution(generator)});
    }
    return players;
}

// TEAMMATE 2: Heap Sort 
void heapify(vector<Player>& players, int n, int i) {
    int smallest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && ranksBefore(players[smallest], players[left])) {
        smallest = left;
    }

    if (right < n && ranksBefore(players[smallest], players[right])) {
        smallest = right;
    }

    if (smallest != i) {
        swap(players[i], players[smallest]);
        heapify(players, n, smallest);
    }
}

void heapSort(vector<Player>& players) {
    int n = players.size();

    for (int i = n / 2 - 1; i >= 0; i--) {
        heapify(players, n, i);
    }

    for (int i = n - 1; i > 0; i--) {
        swap(players[0], players[i]);
        heapify(players, i, 0);
    }
}
// TEAMMATE 3: Merge Sort 
void merge(vector<Player>& players, int left, int mid, int right) {
    vector<Player> leftSide;
    vector<Player> rightSide;

    for (int i = left; i <= mid; i++) {
        leftSide.push_back(players[i]);
    }

    for (int i = mid + 1; i <= right; i++) {
        rightSide.push_back(players[i]);
    }

    int i = 0;
    int j = 0;
    int k = left;

    while (i < leftSide.size() && j < rightSide.size()) {
        if (ranksBefore(rightSide[j], leftSide[i])) {
            players[k] = rightSide[j];
            j++;
        }
        else {
            players[k] = leftSide[i];
            i++;
        }
        k++;
    }

    while (i < leftSide.size()) {
        players[k] = leftSide[i];
        i++;
        k++;
    }

    while (j < rightSide.size()) {
        players[k] = rightSide[j];
        j++;
        k++;
    }
}

void mergeSortHelper(vector<Player>& players, int left, int right) {
    if (left >= right) {
        return;
    }

    int mid = left + (right - left) / 2;

    mergeSortHelper(players, left, mid);
    mergeSortHelper(players, mid + 1, right);

    merge(players, left, mid, right);
}

void mergeSort(vector<Player>& players) {
    mergeSortHelper(players, 0, (int)players.size() - 1);
}

void showPlayers(const vector<Player>& players, bool top) { /// Player Display
    int n = players.size();
    int start = 0;
    int end = n;

    if (n > 10) {
        if (top) {
            end = 10;
        }
        else {
            start = n - 10;
        }
    }

    for (int i = start; i < end; i++) {
        cout << i + 1 << ". "
            << players[i].name
            << " | ID: " << players[i].id
            << " | Score: " << players[i].score << endl;
    }
}

bool isRankedCorrectly(const vector<Player>& players) { /// Leaderboard Check
    for (int i = 1; i < players.size(); i++) {
        if (ranksBefore(players[i], players[i - 1])) {
            return false;
        }
    }

    return true;
}

bool sameLeaderboard(const vector<Player>& a,  /// Same results check
    const vector<Player>& b) {
    if (a.size() != b.size()) {
        return false;
    }

    for (int i = 0; i < a.size(); i++) {
        if (a[i].id != b[i].id ||
            a[i].score != b[i].score ||
            a[i].name != b[i].name) {
            return false;
        }
    }

    return true;
}

// Benchmark BOTH algorithms every time menu options 1, 2 or 3 are selected.
void runComparison(const vector<Player>& original, int choice) {
    vector<Player> heapPlayers = original;
    vector<Player> mergePlayers = original;
    using Clock = chrono::steady_clock;

    auto heapStart = Clock::now();
    heapSort(heapPlayers);
    auto heapEnd = Clock::now();

    auto mergeStart = Clock::now();
    mergeSort(mergePlayers);
    auto mergeEnd = Clock::now();

    double heapMs = chrono::duration<double, milli>(heapEnd - heapStart).count();
    double mergeMs = chrono::duration<double, milli>(mergeEnd - mergeStart).count();

    if (choice == 1) {
        cout << "\nTOP 10 PLAYERS (displayed from Heap Sort)\n";
        showPlayers(heapPlayers, true);
    } else if (choice == 2) {
        cout << "\nBOTTOM 10 PLAYERS (displayed from Heap Sort)\n";
        showPlayers(heapPlayers, false);
    }

    cout << "\n=== SORTING PERFORMANCE: " << original.size() << " PLAYERS ===\n";
    cout << fixed << setprecision(3);
    cout << "Heap Sort : " << heapMs << " ms\n";
    cout << "Merge Sort: " << mergeMs << " ms\n";
    cout << "Faster this run: "
         << (heapMs < mergeMs ? "Heap Sort" : mergeMs < heapMs ? "Merge Sort" : "Tie")
         << '\n';
    cout << "Correct order: "
         << (isRankedCorrectly(heapPlayers) && isRankedCorrectly(mergePlayers) ? "YES" : "NO")
         << '\n';
    cout << "Same results:  " << (sameLeaderboard(heapPlayers, mergePlayers) ? "YES" : "NO")
         << "\n";
    cout << "(Times measure sorting only, not menu display or data generation.)\n";
}

int main() {
    const int PLAYER_COUNT = 100000;
    const vector<Player> players = generatePlayers(PLAYER_COUNT);

    while (true) {
        cout << "\n========== VIDEO GAME LEADERBOARD ==========\n";
        cout << PLAYER_COUNT << " fictional players loaded\n";
        cout << "1. Display Top 10 Players + Compare Times\n";
        cout << "2. Display Bottom 10 Players + Compare Times\n";
        cout << "3. Compare Heap Sort vs. Merge Sort\n";
        cout << "4. Exit\n";
        cout << "Choose an option (1-4): ";

        int choice;
        if (!(cin >> choice)) {
            if (cin.eof()) break;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Please enter a number from 1 to 4.\n";
            continue;
        }
        if (choice == 4) {
            cout << "Goodbye!\n";
            break;
        }
        if (choice >= 1 && choice <= 3)
            runComparison(players, choice);
        else
            cout << "Please choose 1, 2, 3, or 4.\n";
    }
    return 0;
}
