#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <algorithm>

using namespace std;

struct Subshell {
    int n;
    char type; // 's', 'p', 'd', 'f'
    int maxElectrons;
};

struct FilledSubshell {
    int n;
    char type;
    int electrons;
};

// Standard Aufbau filling sequence up to 7p (covers Z = 1 to 118)
const vector<Subshell> AUFBAU_ORDER = {
    {1, 's', 2}, {2, 's', 2}, {2, 'p', 6}, {3, 's', 2}, {3, 'p', 6},
    {4, 's', 2}, {3, 'd', 10}, {4, 'p', 6}, {5, 's', 2}, {4, 'd', 10},
    {5, 'p', 6}, {6, 's', 2}, {4, 'f', 14}, {5, 'd', 10}, {6, 'p', 6},
    {7, 's', 2}, {5, 'f', 14}, {6, 'd', 10}, {7, 'p', 6}
};

// Standard Aufbau exceptions (e.g., Cr=24, Cu=29, Mo=42, Ag=47, etc.)
void applyExceptions(int Z, vector<FilledSubshell>& config) {
    auto adjust = [&](int n1, char t1, int delta1, int n2, char t2, int delta2) {
        for (auto& sub : config) {
            if (sub.n == n1 && sub.type == t1) sub.electrons += delta1;
            if (sub.n == n2 && sub.type == t2) sub.electrons += delta2;
        }
    };

    switch (Z) {
        case 24: adjust(4, 's', -1, 3, 'd', +1); break; // Cr: 4s1 3d5
        case 29: adjust(4, 's', -1, 3, 'd', +1); break; // Cu: 4s1 3d10
        case 41: adjust(5, 's', -1, 4, 'd', +1); break; // Nb: 5s1 4d4
        case 42: adjust(5, 's', -1, 4, 'd', +1); break; // Mo: 5s1 4d5
        case 44: adjust(5, 's', -1, 4, 'd', +1); break; // Ru: 5s1 4d7
        case 45: adjust(5, 's', -1, 4, 'd', +1); break; // Rh: 5s1 4d8
        case 46: adjust(5, 's', -2, 4, 'd', +2); break; // Pd: 5s0 4d10
        case 47: adjust(5, 's', -1, 4, 'd', +1); break; // Ag: 5s1 4d10
        case 78: adjust(6, 's', -1, 5, 'd', +1); break; // Pt: 6s1 5d9
        case 79: adjust(6, 's', -1, 5, 'd', +1); break; // Au: 6s1 5d10
    }

    // Remove any subshell reduced to 0 electrons (like 5s0 in Pd)
    config.erase(
        remove_if(config.begin(), config.end(), [](const FilledSubshell& s) {
            return s.electrons == 0;
        }),
        config.end()
    );
}

// Compute electronic configuration for atomic number Z
vector<FilledSubshell> getElectronicConfig(int Z) {
    vector<FilledSubshell> config;
    int remaining = Z;

    for (const auto& sub : AUFBAU_ORDER) {
        if (remaining <= 0) break;
        int fill = min(remaining, sub.maxElectrons);
        config.push_back({sub.n, sub.type, fill});
        remaining -= fill;
    }

    applyExceptions(Z, config);
    return config;
}

// Format configuration vector into readable string (e.g., "1s2 2s2 2p6")
string formatConfig(const vector<FilledSubshell>& config) {
    string result = "";
    for (size_t i = 0; i < config.size(); ++i) {
        result += to_string(config[i].n) + config[i].type + to_string(config[i].electrons);
        if (i + 1 < config.size()) result += " ";
    }
    return result;
}

// Determine Period (highest principal quantum number n)
int getPeriod(const vector<FilledSubshell>& config) {
    int maxN = 0;
    for (const auto& sub : config) {
        if (sub.n > maxN) maxN = sub.n;
    }
    return maxN;
}

// Determine Block based on the differentiating (last-filled) electron
char getBlock(int Z, const vector<FilledSubshell>& config) {
    if (Z == 2) return 's'; // Helium belongs to s-block by electronic configuration (1s2)
    // Lanthanides (57-70) & Actinides (89-102)
    if ((Z >= 58 && Z <= 71) || (Z >= 90 && Z <= 103)) return 'f';
    return config.back().type;
}

// Calculate Valence Electrons
int getValenceElectrons(int Z, char block, int period, const vector<FilledSubshell>& config) {
    if (Z == 2) return 2; // Helium has 2 valence electrons

    int outerShellElectrons = 0; // Electrons in highest shell (ns + np)
    int penultimateD = 0;        // Electrons in (n-1)d
    int antepenultimateF = 0;    // Electrons in (n-2)f

    for (const auto& sub : config) {
        if (sub.n == period) {
            outerShellElectrons += sub.electrons;
        } else if (sub.n == period - 1 && sub.type == 'd') {
            penultimateD += sub.electrons;
        } else if (sub.n == period - 2 && sub.type == 'f') {
            antepenultimateF += sub.electrons;
        }
    }

    if (block == 's' || block == 'p') {
        return outerShellElectrons;
    } else if (block == 'd') {
        return outerShellElectrons + penultimateD;
    } else { // f-block
        return outerShellElectrons + penultimateD + antepenultimateF;
    }
}

// Classify element type
string getClassification(int Z, char block) {
    if (Z == 2 || Z == 10 || Z == 18 || Z == 36 || Z == 54 || Z == 86 || Z == 118) {
        return "Representative Element (Noble Gas)";
    }
    if (block == 's' || block == 'p') {
        return "Representative Element (Main Group)";
    } else if (block == 'd') {
        return "Transition Element";
    } else {
        return "Inner-Transition Element";
    }
}

// Part 1: Interactive Calculator for Any Element (Z = 1 to 118)
void analyzeElement() {
    int Z;
    cout << "\n==========================================================\n";
    cout << "          ELEMENT PERIODIC PROPERTIES ANALYZER            \n";
    cout << "==========================================================\n";
    cout << "Enter Atomic Number (1 - 118): ";
    cin >> Z;

    if (Z < 1 || Z > 118) {
        cout << "Error: Please enter a valid atomic number between 1 and 118.\n";
        return;
    }

    vector<FilledSubshell> config = getElectronicConfig(Z);
    int period = getPeriod(config);
    char block = getBlock(Z, config);
    int valence = getValenceElectrons(Z, block, period, config);
    string classification = getClassification(Z, block);

    cout << "\n--- Analysis Results for Atomic Number Z = " << Z << " ---\n";
    cout << "Electronic Configuration : " << formatConfig(config) << "\n";
    cout << "Period                   : " << period << "\n";
    cout << "Block                    : " << block << "-block\n";
    cout << "Valence Electrons        : " << valence << "\n";
    cout << "Classification           : " << classification << "\n";
}

// Part 2: Additional Task - Database of First 20 Elements
void displayFirst20Elements() {
    const vector<string> symbols = {
        "H", "He", "Li", "Be", "B", "C", "N", "O", "F", "Ne",
        "Na", "Mg", "Al", "Si", "P", "S", "Cl", "Ar", "K", "Ca"
    };

    cout << "\n====================================================================\n";
    cout << "               DATABASE OF FIRST 20 ELEMENTS (Z = 1 to 20)          \n";
    cout << "====================================================================\n";
    cout << left << setw(10) << "Atomic #"
         << setw(10) << "Symbol"
         << setw(32) << "Electronic Configuration"
         << setw(16) << "Valence e-" << "\n";
    cout << "--------------------------------------------------------------------\n";

    for (int Z = 1; Z <= 20; ++Z) {
        vector<FilledSubshell> config = getElectronicConfig(Z);
        int period = getPeriod(config);
        char block = getBlock(Z, config);
        int valence = getValenceElectrons(Z, block, period, config);

        cout << left << setw(10) << Z
             << setw(10) << symbols[Z - 1]
             << setw(32) << formatConfig(config)
             << setw(16) << valence << "\n";
    }
    cout << "====================================================================\n";
}

int main() {
    int choice;

    do {
        cout << "\n==========================================================\n";
        cout << "   ELECTRONIC CONFIGURATION & PERIODIC TABLE CALCULATOR   \n";
        cout << "==========================================================\n";
        cout << "1. Analyze Element by Atomic Number (Z = 1 - 118)\n";
        cout << "2. Display First 20 Elements Database\n";
        cout << "3. Exit\n";
        cout << "Enter your choice (1-3): ";
        cin >> choice;

        switch (choice) {
            case 1:
                analyzeElement();
                break;
            case 2:
                displayFirst20Elements();
                break;
            case 3:
                cout << "Exiting program. Goodbye!\n";
                break;
            default:
                cout << "Invalid choice. Please enter 1, 2, or 3.\n";
        }
    } while (choice != 3);

    return 0;
}
