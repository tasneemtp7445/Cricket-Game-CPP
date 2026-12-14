#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
#include <iomanip>

using namespace std;

struct InningsResult {
    string teamName;
    int runs = 0;
    int wickets = 0;
    int ballsBowled = 0;
};

int simulateBall() {
    int r = rand() % 100;
    if (r < 28) return 0;       // Dot ball
    if (r < 58) return 1;       // Single
    if (r < 72) return 2;       // Double
    if (r < 76) return 3;       // Three
    if (r < 88) return 4;       // Boundary Four
    if (r < 94) return 6;       // Six!
    return -1;                  // Wicket
}

InningsResult playInnings(const string& battingTeam, int overs, int target = -1) {
    InningsResult res{battingTeam, 0, 0, 0};
    int totalBalls = overs * 6;
    const int maxWickets = 5;

    cout << "\n========================================\n";
    cout << " INNINGS: " << battingTeam << " (" << overs << " Overs)\n";
    if (target != -1) cout << " TARGET: " << target << " runs\n";
    cout << "========================================\n";

    for (int b = 1; b <= totalBalls && res.wickets < maxWickets; ++b) {
        res.ballsBowled = b;
        int outcome = simulateBall();
        int overNum = (b - 1) / 6;
        int ballInOver = (b - 1) % 6 + 1;

        cout << "Over " << overNum << "." << ballInOver << " -> ";
        if (outcome == -1) {
            res.wickets++;
            cout << "OUT! Clean bowled! (" << res.runs << "/" << res.wickets << ")\n";
        } else {
            res.runs += outcome;
            if (outcome == 4) cout << "FOUR! Cracked through covers! ";
            else if (outcome == 6) cout << "SIX! Massive hit over long-on! ";
            else cout << outcome << " run(s). ";
            cout << "[" << res.runs << "/" << res.wickets << "]\n";
        }

        if (target != -1 && res.runs >= target) {
            cout << "\n*** " << battingTeam << " chased down the target! ***\n";
            break;
        }
    }
    return res;
}

int main() {
    srand(static_cast<unsigned int>(time(nullptr)));
    string teamA = "India XI";
    string teamB = "Australia XI";
    int overs = 2;

    cout << "=== C++ CONSOLE CRICKET SIMULATOR ===\n";
    cout << "Enter number of overs (1-5, default 2): ";
    if (!(cin >> overs) || overs < 1 || overs > 5) overs = 2;

    int toss = rand() % 2;
    string firstBat = (toss == 0) ? teamA : teamB;
    string secondBat = (toss == 0) ? teamB : teamA;
    cout << "Toss Result: " << firstBat << " won the toss and elected to bat first.\n";

    InningsResult first = playInnings(firstBat, overs);
    InningsResult second = playInnings(secondBat, overs, first.runs + 1);

    cout << "\n================ MATCH SUMMARY ================\n";
    cout << left << setw(18) << first.teamName << ": " << first.runs << "/" << first.wickets << "\n";
    cout << left << setw(18) << second.teamName << ": " << second.runs << "/" << second.wickets << "\n";
    cout << "-----------------------------------------------\n";
    if (first.runs > second.runs)
        cout << "WINNER: " << first.teamName << " by " << (first.runs - second.runs) << " runs!\n";
    else if (second.runs > first.runs)
        cout << "WINNER: " << second.teamName << " by " << (5 - second.wickets) << " wickets!\n";
    else
        cout << "RESULT: Match Tied!\n";
    cout << "===============================================\n";
    return 0;
}
