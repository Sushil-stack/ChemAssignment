#include <iostream>
#include <iomanip>

using namespace std;

// Function to calculate CaCO3 equivalent: (Mass * 100) / Molecular Weight
double toCaCO3Eq(double mass, double molWeight) {
    return (mass * 100.0) / molWeight;
}

// Part 1: Lime-Soda Requirement Calculator
void calculateLimeSoda() {
    double volume;
    double caHCO3, mgHCO3, caSO4, mgSO4, caCl2, mgCl2;

    cout << "\n======================================================\n";
    cout << "          LIME-SODA REQUIREMENT CALCULATOR            \n";
    cout << "======================================================\n";

    // 1. Accept volume of water
    cout << "Enter volume of water to be treated (in Litres): ";
    cin >> volume;

    if (volume <= 0) {
        cout << "Error: Volume must be greater than 0.\n";
        return;
    }

    // 2. Accept quantities of Ca and Mg salts (in mg/L or ppm)
    cout << "\nEnter concentration of hardness-causing salts (in mg/L):\n";
    cout << "1. Calcium Bicarbonate [Ca(HCO3)2] : "; cin >> caHCO3;
    cout << "2. Magnesium Bicarbonate [Mg(HCO3)2]: "; cin >> mgHCO3;
    cout << "3. Calcium Sulphate [CaSO4]        : "; cin >> caSO4;
    cout << "4. Magnesium Sulphate [MgSO4]      : "; cin >> mgSO4;
    cout << "5. Calcium Chloride [CaCl2]        : "; cin >> caCl2;
    cout << "6. Magnesium Chloride [MgCl2]      : "; cin >> mgCl2;

    // Convert all salt concentrations to CaCO3 equivalents (in mg/L)
    // Molecular weights: Ca(HCO3)2=162, Mg(HCO3)2=146, CaSO4=136, MgSO4=120, CaCl2=111, MgCl2=95
    double eq_caHCO3 = toCaCO3Eq(caHCO3, 162.0);
    double eq_mgHCO3 = toCaCO3Eq(mgHCO3, 146.0);
    double eq_caSO4  = toCaCO3Eq(caSO4, 136.0);
    double eq_mgSO4  = toCaCO3Eq(mgSO4, 120.0);
    double eq_caCl2  = toCaCO3Eq(caCl2, 111.0);
    double eq_mgCl2  = toCaCO3Eq(mgCl2, 95.0);

    // 3. Calculate Theoretical Lime Requirement [Ca(OH)2, Mol. Wt. = 74]
    // Lime is needed for: Ca(HCO3)2 + 2*Mg(HCO3)2 + MgSO4 + MgCl2
    double limeCaCO3Sum = eq_caHCO3 + (2.0 * eq_mgHCO3) + eq_mgSO4 + eq_mgCl2;
    double lime_mg = (74.0 / 100.0) * limeCaCO3Sum * volume;
    double lime_kg = lime_mg / 1000000.0; // Convert mg to kg

    // 4. Calculate Theoretical Soda Requirement [Na2CO3, Mol. Wt. = 106]
    // Soda is needed for permanent hardness: CaSO4 + MgSO4 + CaCl2 + MgCl2
    double sodaCaCO3Sum = eq_caSO4 + eq_mgSO4 + eq_caCl2 + eq_mgCl2;
    double soda_mg = (106.0 / 100.0) * sodaCaCO3Sum * volume;
    double soda_kg = soda_mg / 1000000.0; // Convert mg to kg

    // 5. Display Results
    cout << fixed << setprecision(4);
    cout << "\n--- Theoretical Chemical Requirements ---\n";
    cout << "Lime [Ca(OH)2] Required : " << lime_kg << " kg  (" << lime_mg / 1000.0 << " g)\n";
    cout << "Soda [Na2CO3]  Required : " << soda_kg << " kg  (" << soda_mg / 1000.0 << " g)\n";
    cout << "Total Chemicals         : " << (lime_kg + soda_kg) << " kg\n";
}

// Part 2: Menu-Driven Softening Methods Info & Comparison
void compareSofteningMethods() {
    int subChoice;
    do {
        cout << "\n======================================================\n";
        cout << "         WATER SOFTENING METHODS - COMPARISON         \n";
        cout << "======================================================\n";
        cout << "1. Lime-Soda Process\n";
        cout << "2. Zeolite (Permutit) Process\n";
        cout << "3. Ion Exchange (Demineralization) Process\n";
        cout << "4. Side-by-Side Comparison Summary\n";
        cout << "5. Return to Main Menu\n";
        cout << "Select an option (1-5): ";
        cin >> subChoice;

        switch (subChoice) {
            case 1:
                cout << "\n[1. LIME-SODA PROCESS]\n";
                cout << "* Working Principle:\n";
                cout << "  Soluble calcium and magnesium salts are chemically converted into\n";
                cout << "  insoluble precipitates (CaCO3 and Mg(OH)2) by adding calculated\n";
                cout << "  amounts of slaked lime [Ca(OH)2] and soda ash [Na2CO3], followed\n";
                cout << "  by sedimentation and filtration.\n";
                cout << "* Major Advantages:\n";
                cout << "  - Economical for treating large volumes of water.\n";
                cout << "  - Reduces overall mineral content and alkalinity of water.\n";
                cout << "  - Removes iron, manganese, and reduces pathogenic bacteria due to high pH.\n";
                break;

            case 2:
                cout << "\n[2. ZEOLITE (PERMUTIT) PROCESS]\n";
                cout << "* Working Principle:\n";
                cout << "  Hard water is passed through a bed of sodium zeolite (Na2O.Al2O3.xSiO2.yH2O).\n";
                cout << "  The zeolite exchanges its loosely held Na+ ions for hardness-causing\n";
                cout << "  Ca2+ and Mg2+ ions. Exhausted beds are regenerated using 10% NaCl brine.\n";
                cout << "* Major Advantages:\n";
                cout << "  - Removes hardness almost completely (residual hardness ~10 ppm).\n";
                cout << "  - Compact equipment requiring very little floor space.\n";
                cout << "  - No sludge formation, making disposal clean and easy.\n";
                break;

            case 3:
                cout << "\n[3. ION EXCHANGE (DEMINERALIZATION) PROCESS]\n";
                cout << "* Working Principle:\n";
                cout << "  Water passes through two resin beds: a Cation Exchanger (RH+) that swaps\n";
                cout << "  all cations (Ca2+, Mg2+, Na+) for H+ ions, and an Anion Exchanger (ROH-)\n";
                cout << "  that swaps all anions (Cl-, SO4^2-) for OH- ions. H+ and OH- combine to\n";
                cout << "  form pure deionized water.\n";
                cout << "* Major Advantages:\n";
                cout << "  - Produces ultra-pure water (0-2 ppm hardness), ideal for high-pressure boilers.\n";
                cout << "  - Removes both cationic and anionic impurities completely.\n";
                cout << "  - Capable of softening highly acidic or alkaline water.\n";
                break;

            case 4:
                cout << "\n[SIDE-BY-SIDE COMPARISON]\n";
                cout << "--------------------------------------------------------------------------\n";
                cout << left << setw(18) << "Parameter" 
                     << setw(18) << "Lime-Soda" 
                     << setw(18) << "Zeolite" 
                     << setw(20) << "Ion Exchange" << "\n";
                cout << "--------------------------------------------------------------------------\n";
                cout << left << setw(18) << "Residual Hardness" 
                     << setw(18) << "15 - 50 ppm" 
                     << setw(18) << "~10 ppm" 
                     << setw(20) << "0 - 2 ppm" << "\n";
                cout << left << setw(18) << "Sludge Formation" 
                     << setw(18) << "Yes (High)" 
                     << setw(18) << "No" 
                     << setw(20) << "No" << "\n";
                cout << left << setw(18) << "Operating Cost" 
                     << setw(18) << "Low" 
                     << setw(18) << "Moderate" 
                     << setw(20) << "High" << "\n";
                cout << left << setw(18) << "Boiler Suitability" 
                     << setw(18) << "Low Pressure" 
                     << setw(18) << "Medium Pressure" 
                     << setw(20) << "High Pressure" << "\n";
                cout << "--------------------------------------------------------------------------\n";
                break;

            case 5:
                cout << "Returning to Main Menu...\n";
                break;

            default:
                cout << "Invalid choice. Please enter a number between 1 and 5.\n";
        }
    } while (subChoice != 5);
}

int main() {
    int mainChoice;

    do {
        cout << "\n======================================================\n";
        cout << "   UNIT II: WATER SOFTENING & BOILER TREATMENT SUITE  \n";
        cout << "======================================================\n";
        cout << "1. Calculate Lime & Soda Requirements\n";
        cout << "2. Explore & Compare Water Softening Methods\n";
        cout << "3. Exit\n";
        cout << "Enter your choice (1-3): ";
        cin >> mainChoice;

        switch (mainChoice) {
            case 1:
                calculateLimeSoda();
                break;
            case 2:
                compareSofteningMethods();
                break;
            case 3:
                cout << "Exiting program. Goodbye!\n";
                break;
            default:
                cout << "Invalid input. Please enter 1, 2, or 3.\n";
        }
    } while (mainChoice != 3);

    return 0;
}