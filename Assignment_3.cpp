#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>

using namespace std;

// Structure to store polymer details
struct Polymer {
    string name;
    string alias;
    string classification; // Thermoplastic, Thermosetting, or Elastomer (Thermoplastic-type)
    string monomers;
    string properties;
    string applications;
};

// Helper function to convert string to lowercase for case-insensitive matching
string toLower(string str) {
    transform(str.begin(), str.end(), str.begin(), [](unsigned char c) {
        return tolower(c);
    });
    return str;
}

// Function to initialize the database of 10 polymers
vector<Polymer> getPolymerDatabase() {
    return {
        {
            "PVC", "Polyvinyl Chloride",
            "Thermoplastic",
            "Vinyl Chloride (CH2=CH-Cl)",
            "Flame-retardant, chemically resistant to acids/alkalis, rigid (can be plasticized for flexibility), good electrical insulator.",
            "Water and drainage pipes, cable insulation, window frames, flooring, synthetic leather."
        },
        {
            "PMMA", "Polymethyl Methacrylate (Plexiglass / Acrylic)",
            "Thermoplastic",
            "Methyl Methacrylate (CH2=C(CH3)-COOCH3)",
            "High optical transparency (92% light transmission), shatter-resistant, UV/weather resistant, lightweight.",
            "Aircraft canopies, automotive taillights, optical lenses, protective screens, signboards."
        },
        {
            "Teflon", "Polytetrafluoroethylene (PTFE)",
            "Thermoplastic",
            "Tetrafluoroethylene (CF2=CF2)",
            "Extremely low coefficient of friction, high thermal stability (up to 260°C), chemically inert to almost all chemicals, non-stick.",
            "Non-stick cookware coatings, chemical tank linings, gaskets, seals, low-friction bearings, electrical wire insulation."
        },
        {
            "Nylon-6", "Polycaprolactam",
            "Thermoplastic",
            "Caprolactam (C6H11NO)",
            "High tensile strength, excellent abrasion resistance, tough, elastic, resistant to oils and solvents.",
            "Tire cords, ropes, fishing nets, industrial gears, conveyor belts, textile fibers."
        },
        {
            "Nylon-6,6", "Polyhexamethylene adipamide",
            "Thermoplastic",
            "Hexamethylene diamine + Adipic acid",
            "High mechanical strength, high melting point (~265°C), good wear resistance, self-lubricating.",
            "Mechanical gears, bearings, bristles for brushes, parachutes, carpets, automotive engine parts."
        },
        {
            "Polyester", "Polyethylene Terephthalate (PET / Terylene / Dacron)",
            "Thermoplastic",
            "Ethylene glycol + Terephthalic acid (or Dimethyl terephthalate)",
            "High tensile strength, crease-resistant, low moisture absorption, good gas barrier, durable.",
            "Beverage bottles, synthetic textile fabrics, magnetic recording tapes, safety belts, food packaging films."
        },
        {
            "Phenol-formaldehyde resin", "Bakelite",
            "Thermosetting",
            "Phenol + Formaldehyde",
            "Hard, rigid, infusible, high heat resistance, excellent electrical insulator, resistant to water and solvents.",
            "Electrical switches and plugs, saucepan handles, radio/TV cabinets, brake linings, adhesives for plywood."
        },
        {
            "Urea-formaldehyde resin", "UF Resin",
            "Thermosetting",
            "Urea + Formaldehyde",
            "Colorless/translucent (accepts bright pigments), hard, scratch-resistant, good electrical insulator, high tensile strength.",
            "Unbreakable tableware, electrical switchboards, decorative laminates (Sunmica), wood adhesives, buttons."
        },
        {
            "Buna-N", "Nitrile Rubber (NBR)",
            "Elastomer (Thermoplastic-based synthetic rubber)",
            "1,3-Butadiene + Acrylonitrile",
            "Excellent resistance to oils, fuels, and organic solvents; high abrasion resistance; good tensile strength.",
            "Fuel hoses, oil seals, O-rings, gaskets, conveyor belts, protective gloves."
        },
        {
            "Buna-S", "Styrene-Butadiene Rubber (SBR)",
            "Elastomer (Thermoplastic-based synthetic rubber)",
            "1,3-Butadiene + Styrene",
            "High abrasion resistance, good load-bearing capacity, resilient, economical (swells in oils/solvents).",
            "Automobile tires, footwear soles, floor tiles, wire/cable insulation, belting."
        }
    };
}

// Function to display formatted details of a single polymer
void displayPolymerDetails(const Polymer& p) {
    cout << "\n======================================================\n";
    cout << " POLYMER PROFILE: " << p.name << " (" << p.alias << ")\n";
    cout << "======================================================\n";
    cout << "1. Classification : " << p.classification << "\n";
    cout << "2. Monomer(s)     : " << p.monomers << "\n";
    cout << "3. Key Properties : " << p.properties << "\n";
    cout << "4. Applications   : " << p.applications << "\n";
    cout << "======================================================\n";
}

// Function to search by user-typed polymer name
void searchPolymerByName(const vector<Polymer>& db) {
    string query;
    cout << "\nEnter polymer name (e.g., PVC, Teflon, Nylon-6,6, Buna-N): ";
    cin.ignore(); // Clear input buffer
    getline(cin, query);

    string qLower = toLower(query);
    bool found = false;

    for (const auto& p : db) {
        if (toLower(p.name) == qLower || toLower(p.alias).find(qLower) != string::npos) {
            displayPolymerDetails(p);
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "\n[Not Found] '" << query << "' is not in the database.\n";
        cout << "Tip: Use Option 2 from the main menu to view all supported polymers.\n";
    }
}

// Function to select from a numbered list
void selectFromList(const vector<Polymer>& db) {
    cout << "\n--- Available Polymers ---\n";
    for (size_t i = 0; i < db.size(); ++i) {
        cout << (i + 1) << ". " << db[i].name << " (" << db[i].alias << ")\n";
    }
    cout << "Select polymer number (1-" << db.size() << "): ";

    int idx;
    cin >> idx;

    if (idx >= 1 && idx <= static_cast<int>(db.size())) {
        displayPolymerDetails(db[idx - 1]);
    } else {
        cout << "Invalid selection. Please try again.\n";
    }
}

// Function to filter by Thermoplastic vs Thermosetting
void filterByCategory(const vector<Polymer>& db) {
    int catChoice;
    cout << "\n--- Filter by Polymer Type ---\n";
    cout << "1. Thermoplastics\n";
    cout << "2. Thermosetting Polymers\n";
    cout << "3. Elastomers (Synthetic Rubbers)\n";
    cout << "Choose category (1-3): ";
    cin >> catChoice;

    string keyword;
    if (catChoice == 1) keyword = "Thermoplastic";
    else if (catChoice == 2) keyword = "Thermosetting";
    else if (catChoice == 3) keyword = "Elastomer";
    else {
        cout << "Invalid category.\n";
        return;
    }

    cout << "\nPolymers matching [" << keyword << "]:\n";
    for (const auto& p : db) {
        if (p.classification.find(keyword) != string::npos) {
            cout << " - " << p.name << " (" << p.alias << ") -> Monomers: " << p.monomers << "\n";
        }
    }
}

int main() {
    vector<Polymer> polymers = getPolymerDatabase();
    int choice;

    do {
        cout << "\n======================================================\n";
        cout << "     UNIT IV: POLYMER IDENTIFICATION SYSTEM           \n";
        cout << "======================================================\n";
        cout << "1. Search Polymer by Name (Type name directly)\n";
        cout << "2. Select Polymer from List (1 - 10)\n";
        cout << "3. Filter Polymers by Type (Thermoplastic / Thermosetting)\n";
        cout << "4. Exit\n";
        cout << "Enter your choice (1-4): ";
        cin >> choice;

        switch (choice) {
            case 1:
                searchPolymerByName(polymers);
                break;
            case 2:
                selectFromList(polymers);
                break;
            case 3:
                filterByCategory(polymers);
                break;
            case 4:
                cout << "Exiting Polymer Identification System. Goodbye!\n";
                break;
            default:
                cout << "Invalid choice. Please enter a number between 1 and 4.\n";
        }
    } while (choice != 4);

    return 0;
}
