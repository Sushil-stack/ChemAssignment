#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

// DEVELOPMENT OF A WATER QUALITY ANALYSIS PROGRAM 
string getHardnessCategory(double hardness) {
    if (hardness < 0) {
        return "Invalid reading";
    } else if (hardness <= 60.0) {
        return "Soft";
    } else if (hardness <= 120.0) {
        return "Moderately Hard";
    } else if (hardness <= 180.0) {
        return "Hard";
    } else {
        return "Very Hard";
    }
}

int main() {
    double S, V, M;

    // --- PART 1: Total Hardness from EDTA Titration ---
    cout << "==============================================\n";
    cout << "     WATER QUALITY ANALYSIS (EDTA METHOD)     \n";
    cout << "==============================================\n";

    // 1. Accept volume of water sample
    cout << "Enter volume of water sample (S) in mL: ";
    cin >> S;

    // Basic input validation to prevent division by zero
    if (S <= 0) {
        cout << "Error: Volume of water sample must be greater than 0.\n";
        return 1;
    }

    // 2. Accept volume of EDTA consumed
    cout << "Enter volume of EDTA consumed (V) in mL: ";
    cin >> V;

    // 3. Accept molarity of EDTA
    cout << "Enter molarity of EDTA (M): ";
    cin >> M;

    if (V < 0 || M < 0) {
        cout << "Error: Volume and Molarity cannot be negative.\n";
        return 1;
    }

    // 4. Calculate total hardness in mg/L (ppm) as CaCO3
    double totalHardness = (V * M * 100000.0) / S;

    // 5. Display results and category
    cout << fixed << setprecision(2);
    cout << "\n--- Titration Results ---\n";
    cout << "Total Hardness : " << totalHardness << " ppm (mg/L as CaCO3)\n";
    cout << "Water Category : " << getHardnessCategory(totalHardness) << "\n";


    // --- PART 2: Additional Task (Temporary vs. Permanent Hardness %) ---
    cout << "\n==============================================\n";
    cout << "    TEMPORARY & PERMANENT HARDNESS ANALYSIS   \n";
    cout << "==============================================\n";

    double tempHardness, permHardness;

    cout << "Enter Temporary Hardness (in ppm): ";
    cin >> tempHardness;

    cout << "Enter Permanent Hardness (in ppm): ";
    cin >> permHardness;

    if (tempHardness < 0 || permHardness < 0) {
        cout << "Error: Hardness values cannot be negative.\n";
        return 1;
    }

    double sumHardness = tempHardness + permHardness;

    if (sumHardness == 0) {
        cout << "Total hardness is 0 ppm. Percentage contribution cannot be calculated.\n";
    } else {
        double tempPercentage = (tempHardness / sumHardness) * 100.0;
        double permPercentage = (permHardness / sumHardness) * 100.0;

        cout << "\n--- Percentage Contribution ---\n";
        cout << "Total Hardness      : " << sumHardness << " ppm\n";
        cout << "Temporary Hardness (%) : " << tempPercentage << "%\n";
        cout << "Permanent Hardness (%) : " << permPercentage << "%\n";
    }

    return 0;
}
