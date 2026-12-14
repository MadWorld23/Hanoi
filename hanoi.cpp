#include <iostream>
#include <vector>
#include <string>
#include <thread>
#include <chrono>
#include <limits>


std::vector<std::vector<int>> towers(3); // 3 Stäbe, jeder hält seine Platten (Zahlen 1..n, 1 = kleinste)
int n;
long long moveCount = 0;

// Bildschirm löschen (ANSI-Escape, funktioniert unter Linux/macOS und Windows 10+)
void clearScreen() {
    std::cout << "\033[2J\033[1;1H";
}

// Eine Platte als farbigen Balken zeichnen
std::string diskStr(int disk, int maxWidth) {
    if (disk == 0) { // leerer Stab -> nur der Stab selbst
        int pad = (maxWidth - 1) / 2;
        return std::string(pad, ' ') + "\033[97m|\033[0m" + std::string(maxWidth - pad - 1, ' ');
    }
    int w = 2 * disk + 1;
    int pad = (maxWidth - w) / 2;
    int color = 31 + ((disk - 1) % 6); // abwechselnde Farben pro Platte
    return std::string(pad, ' ') + "\033[" + std::to_string(color) +
           "m" + std::string(w, '#') + "\033[0m" +
           std::string(maxWidth - pad - w, ' ');
}

// Aktuellen Zustand aller drei Türme zeichnen
void draw(int delayMs) {
    const int maxWidth = 2 * n + 3;
    clearScreen();

    // Platten von oben nach unten
    for (int level = n; level >= 1; --level) {
        for (int t = 0; t < 3; ++t) {
            if ((int)towers[t].size() >= level) {
                int disk = towers[t][towers[t].size() - level];
                std::cout << diskStr(disk, maxWidth) << "  ";
            } else {
                std::cout << diskStr(0, maxWidth) << "  ";
            }
        }
        std::cout << "\033[0m\n";
    }

    // Sockel + Beschriftung
    for (int t = 0; t < 3; ++t) {
        std::cout << "\033[97m" << std::string(maxWidth, '=') << "\033[0m  ";
    }
    std::cout << "\n";
    const char names[3] = {'A', 'B', 'C'};
    for (int t = 0; t < 3; ++t) {
        int pad = maxWidth / 2;
        std::cout << std::string(pad, ' ') << names[t]
                  << std::string(maxWidth - pad - 1, ' ') << "  ";
    }
    std::cout << "\n\nZüge: " << moveCount << " von " << ((1LL << n) - 1) << "\n";

    std::this_thread::sleep_for(std::chrono::milliseconds(delayMs));
}

// Einen Zug ausführen und neu zeichnen
void moveDisk(int from, int to, int delayMs) {
    int disk = towers[from].back();
    towers[from].pop_back();
    towers[to].push_back(disk);
    ++moveCount;
    std::cout << "\033[K\033[s"; // Zeile reservieren
    draw(delayMs);
    std::cout << "-> Platte " << disk << " von " << char('A' + from)
              << " nach " << char('A' + to) << "\n";
}

// Rekursive Lösung: bewege n Platten von 'from' nach 'to' über 'via'
void hanoi(int count, int from, int to, int via, int delayMs) {
    if (count == 0) return;
    hanoi(count - 1, from, via, to, delayMs); // oberste count-1 nach 'via'
    moveDisk(from, to, delayMs);              // größte Platte direkt ans Ziel
    hanoi(count - 1, via, to, from, delayMs); // Rest von 'via' aufs Ziel
}

int main() {
    int delayMs = 400;
    bool valid = false;

    std::cout << "=== Tuerme von Hanoi ===\n";

    while (!valid) {
        std::cout << "Anzahl Platten (1-20): ";
        if (!(std::cin >> n)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Bitte eine ganze Zahl eingeben!\n";
            continue;
        }
        if (n >= 1 && n <= 20) valid = true;
        else std::cout << "Zahl muss zwischen 1 und 20 liegen.\n";
    }

    std::cout << "Geschwindigkeit in ms pro Zug (z.B. 300, Enter = 400): ";
    if (std::cin.peek() == '\n' || !(std::cin >> delayMs)) {
        delayMs = 400;
        std::cin.clear();
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    // Startaufbau: alle Platten auf Stab A (größte unten)
    towers[0].clear(); towers[1].clear(); towers[2].clear();
    for (int d = n; d >= 1; --d) towers[0].push_back(d);

    std::cout << "Start mit Enter...\n";
    std::cin.get();

    draw(delayMs);
    hanoi(n, 0, 2, 1, delayMs); // von A nach C über B

    std::cout << "\nFertig! Gelöst in " << moveCount << " Zuegen"
              << " (optimal: " << ((1LL << n) - 1) << ").\n";
    return 0;
}
