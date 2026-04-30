

#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
#include <iomanip>
#include <string>
#include <map>

using namespace std;


#define RESET   "\033[0m"
#define BOLD    "\033[1m"
#define GREEN   "\033[32m"
#define CYAN    "\033[36m"
#define YELLOW  "\033[33m"
#define RED     "\033[31m"
#define MAGENTA "\033[35m"
#define BLUE    "\033[34m"



struct CoinResult {
    map<int, int, greater<int>> coinUsed;
    int totalCoins;
    bool success;
    string method;
};


CoinResult greedy(int amount, vector<int> denominations) {
    CoinResult result;
    result.totalCoins = 0;
    result.success = false;
    result.method = "Greedy";


    sort(denominations.begin(), denominations.end(), greater<int>());

    int remaining = amount;
    for (int coin : denominations) {
        if (coin <= remaining) {
            int count = remaining / coin;
            remaining -= count * coin;
            if (count > 0) result.coinUsed[coin] = count;
            result.totalCoins += count;
        }
    }

    result.success = (remaining == 0);
    return result;
}



CoinResult dp(int amount, vector<int> denominations) {
    CoinResult result;
    result.totalCoins = 0;
    result.success = false;
    result.method = "Dynamic Programming";


    vector<int> dpTable(amount + 1, INT_MAX);
    vector<int> lastCoin(amount + 1, -1); 
    dpTable[0] = 0;

    for (int i = 1; i <= amount; i++) {
        for (int coin : denominations) {
            if (coin <= i && dpTable[i - coin] != INT_MAX) {
                if (dpTable[i - coin] + 1 < dpTable[i]) {
                    dpTable[i] = dpTable[i - coin] + 1;
                    lastCoin[i] = coin;
                }
            }
        }
    }

    if (dpTable[amount] == INT_MAX) {
        result.success = false;
        return result;
    }


    result.totalCoins = dpTable[amount];
    result.success = true;
    int cur = amount;
    while (cur > 0) {
        int coin = lastCoin[cur];
        result.coinUsed[coin]++;
        cur -= coin;
    }

    return result;
}



bool isGreedyOptimal(int amount, vector<int>& denominations) {
    CoinResult g = greedy(amount, denominations);
    CoinResult d = dp(amount, denominations);
    if (!g.success || !d.success) return false;
    return g.totalCoins == d.totalCoins;
}



void printBanner() {
    cout << CYAN << BOLD;
    cout << "\n";
    cout << "  ╔══════════════════════════════════════════════╗\n";
    cout << "  ║      MINIMUM COIN CHANGE SYSTEM              ║\n";
    cout << "  ║      Greedy + DP | Edge Case Handling        ║\n";
    cout << "  ╚══════════════════════════════════════════════╝\n";
    cout << RESET << "\n";
}

void printDivider() {
    cout << CYAN << "  ──────────────────────────────────────────────\n" << RESET;
}

void printResult(const CoinResult& result, int amount) {
    if (!result.success) {
        cout << RED << BOLD << "\n  ✗ Cannot make amount " << amount
             << " with given denominations!\n" << RESET;
        return;
    }

    cout << GREEN << BOLD << "\n  ✓ Method: " << result.method << RESET << "\n";
    cout << "  Amount: " << BOLD << amount << RESET << "\n";
    printDivider();

    cout << YELLOW << BOLD << "  Coins/Notes Used:\n" << RESET;
    for (auto& [denom, count] : result.coinUsed) {
        cout << "    " << MAGENTA << setw(6) << denom << RESET
             << "  x  " << BOLD << count << RESET
             << "   =   " << GREEN << (denom * count) << RESET << "\n";
    }

    printDivider();
    cout << BOLD << "  Total Coins/Notes: " << GREEN << result.totalCoins << RESET << "\n";
}

void printWarning(const string& msg) {
    cout << YELLOW << BOLD << "\n  ⚠ WARNING: " << msg << RESET << "\n";
}

void printError(const string& msg) {
    cout << RED << BOLD << "\n  ✗ ERROR: " << msg << RESET << "\n";
}



vector<int> getBangladeshiTaka() {

    return {1, 2, 5, 10, 20, 50, 100, 200, 500, 1000};
}

vector<int> getUSDollars() {

    return {1, 5, 10, 25, 50, 100};
}

vector<int> getIndianRupee() {

    return {1, 2, 5, 10, 20, 50, 100, 200, 500, 2000};
}

vector<int> getNonCanonical() {

    return {1, 3, 4};
}


void analyze(int amount, vector<int> denominations, const string& systemName) {
    cout << "\n" << BLUE << BOLD << "  System : " << systemName << RESET << "\n";
    cout << BLUE << "  Denominations: { ";
    sort(denominations.begin(), denominations.end(), greater<int>());
    for (int d : denominations) cout << d << " ";
    cout << "}" << RESET << "\n";


    if (amount <= 0) {
        printError("Amount must be a positive integer.");
        return;
    }
    if (denominations.empty()) {
        printError("No denominations provided.");
        return;
    }


    CoinResult greedyRes = greedy(amount, denominations);
    printResult(greedyRes, amount);


    bool optimal = isGreedyOptimal(amount, denominations);
    if (!greedyRes.success) {
        printWarning("Greedy could NOT make the exact amount.");
    } else if (!optimal) {
        printWarning("Greedy is NOT optimal for this denomination system!");
        cout << CYAN << "  → Falling back to Dynamic Programming...\n" << RESET;
        CoinResult dpRes = dp(amount, denominations);
        printResult(dpRes, amount);
        cout << YELLOW << "  Coins saved by DP: "
             << (greedyRes.totalCoins - dpRes.totalCoins)
             << RESET << "\n";
    } else {
        cout << GREEN << "  ✓ Greedy IS optimal for this system.\n" << RESET;
    }
}



void interactiveMode() {
    cout << CYAN << BOLD << "\n  Enter amount: " << RESET;
    int amount;
    cin >> amount;

    if (cin.fail() || amount < 0) {
        cin.clear();
        cin.ignore(1000, '\n');
        printError("Invalid amount. Please enter a non-negative integer.");
        return;
    }

    cout << CYAN << BOLD << "  Enter number of denominations: " << RESET;
    int n;
    cin >> n;

    if (cin.fail() || n <= 0 || n > 50) {
        cin.clear();
        cin.ignore(1000, '\n');
        printError("Invalid denomination count (must be 1–50).");
        return;
    }

    vector<int> denoms(n);
    cout << CYAN << "  Enter denominations (space-separated): " << RESET;
    for (int i = 0; i < n; i++) {
        cin >> denoms[i];
        if (denoms[i] <= 0) {
            printError("All denominations must be positive.");
            return;
        }
    }

    // Remove duplicates
    sort(denoms.begin(), denoms.end());
    denoms.erase(unique(denoms.begin(), denoms.end()), denoms.end());

    analyze(amount, denoms, "Custom System");
}



int main() {
    printBanner();

    int choice = 0;
    bool running = true;

    while (running) {
        cout << BOLD << "\n  ┌─ Menu ───────────────────────────────────┐\n";
        cout << "  │  1. Bangladeshi Taka (BDT)                │\n";
        cout << "  │  2. US Dollar (Cents)                     │\n";
        cout << "  │  3. Indian Rupee (INR)                    │\n";
        cout << "  │  4. Non-Canonical System Demo {1,3,4}     │\n";
        cout << "  │  5. Custom Input                          │\n";
        cout << "  │  6. Exit                                  │\n";
        cout << "  └───────────────────────────────────────────┘\n" << RESET;
        cout << CYAN << "  Choice: " << RESET;
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            printError("Invalid input.");
            continue;
        }

        switch (choice) {
            case 1: {
                int amount;
                cout << CYAN << "  Enter BDT amount: " << RESET;
                cin >> amount;
                analyze(amount, getBangladeshiTaka(), "Bangladeshi Taka (BDT)");
                break;
            }
            case 2: {
                int amount;
                cout << CYAN << "  Enter amount in cents: " << RESET;
                cin >> amount;
                analyze(amount, getUSDollars(), "US Dollar (in cents)");
                break;
            }
            case 3: {
                int amount;
                cout << CYAN << "  Enter INR amount: " << RESET;
                cin >> amount;
                analyze(amount, getIndianRupee(), "Indian Rupee (INR)");
                break;
            }
            case 4: {
                int amount;
                cout << CYAN << "  Enter amount (try 6 to see greedy fail): " << RESET;
                cin >> amount;
                analyze(amount, getNonCanonical(), "Non-Canonical {1, 3, 4}");
                break;
            }
            case 5:
                interactiveMode();
                break;
            case 6:
                running = false;
                cout << GREEN << BOLD << "\n  Goodbye!\n\n" << RESET;
                break;
            default:
                printError("Choose 1–6.");
        }
    }

    return 0;
}