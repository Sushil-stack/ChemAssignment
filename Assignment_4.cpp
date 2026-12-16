#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>

using namespace std;

struct Polymer {
    string name;
    string fullName;
    string type;        // Strictly "Thermoplastic" or "Thermosetting"
    string monomers;
    string properties;
    string applications;
};

// Convert string to lowercase for case-insensitive user input
string toLower(string s) {
    transform(s.begin(), s.end(), s.begin(), [](unsigned char c) {
        return tolower(c);
    });
    return s;
}

vector<Polymer> loadPolymers() {
    return {
        {
            "PVC", "Polyvinyl Chloride",
            "Thermoplastic",
            "Vinyl Chloride (CH2=CH-Cl)",
            "Flame-retardant, chemically resistant to acids and alkalis, good electrical insulator, rigid (flexible when plasticized).",
            "Water and drainage pipes, electrical cable insulation, window frames, flooring, synthetic leather."
        },
        {
            "PMMA", "Polymethyl Methacrylate (Plexiglass / Acrylic)",
            "Thermoplastic",
            "Methyl Methacrylate (CH2=C(CH3)-COOCH3)",
            "High optical transparency (~92% light transmission), shatter-resistant, UV and weather resistant, lightweight.",
            "Aircraft canopies, automotive taillights, optical lenses, protective screens, signboards."
        },
        {
            "Teflon", "Polytetrafluoroethylene (PTFE)",
            "Thermoplastic",
            "Tetrafluoroethylene (CF2=CF2)",
            "Extremely low friction, non-stick surface, high thermal stability (up to 260°C), chemically inert.",
            "Non-stick cookware coatings, chemical tank linings, gaskets, seals, low-friction bearings."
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
            "Mechanical gears, bearings, brush bristles, parachutes, carpets, automotive engine parts."
        },
        {
            "Polyester", "Polyethylene Terephthalate (PET / Terylene)",
            "Thermoplastic",
            "Ethylene glycol + Terephthalic acid",
            "High tensile strength, crease-resistant, low moisture absorption, durable, good gas barrier.",
            "Beverage bottles, synthetic textile fabrics, magnetic recording tapes, safety belts, food packaging."
        },
        {
            "Phenol-formaldehyde resin", "Bakelite",
            "Thermosetting",
            "Phenol + Formaldehyde",
            "Hard, rigid, infusible, high heat resistance, excellent electrical insulator, water and solvent resistant.",
            "Electrical switches and plugs, cookware handles, appliance cabinets, brake linings, plywood adhesives."
        },
        {
            "Urea-formaldehyde resin", "UF Resin",
            "Thermosetting",
            "Urea + Formaldehyde",
            "Colorless/translucent (accepts bright pigments), hard, scratch-resistant, good electrical insulator.",
            "Unbreakable tableware, electrical switchboards, decorative laminates (Sunmica), wood adhesives."
        },
        {
            "Buna-N", "Nitrile Rubber (NBR)",
            "Thermoplastic",
            "1,3-Butadiene + Acrylonitrile",
            "Excellent resistance to oils, fuels, and organic solvents; high abrasion resistance; high tensile strength.",
            "Fuel hoses, oil seals, O-rings, gaskets, conveyor belts, oil-resistant gloves."
        },
        {
            "Buna-S", "Styrene-Butadiene Rubber (SBR)",
            "Thermoplastic",
            "1,3-Butadiene + Styrene",
            "High abrasion resistance, good load-bearing capacity, resilient, cost-effective (swells in oils).",
            "Automobile tires, footwear soles, floor tiles, wire and cable insulation, industrial belting."
        }
    };
}

void displayPolymer(const Polymer& p) {
    cout << "\n------------------------------------------------------\n";
    cout << "Polymer Name   : " << p.name << " (" << p.fullName << ")\n";
    cout << "Classification : " << p.type << " Polymer\n";
    cout << "Monomer(s)     : " << p.monomers << "\n";
    cout << "Properties     : " << p.properties << "\n";
    cout << "Applications   : " << p.applications << "\n";
    cout << "------------------------------------------------------\n";
}

void searchByName(const vector<Polymer>& db) {
    string input;
    cout << "\nEnter Polymer Name (e.g., PVC, Teflon, Nylon-6,6, Buna-N): ";
    cin.ignore();
    getline(cin, input);

    string target = toLower(input);
    for (const auto& p : db) {
        if (toLower(p.name) == target || toLower(p.fullName).find(target) != string::npos) {
            displayPolymer(p);
            return;
        }
    }
    cout << "\nPolymer \"" << input << "\" not found. Check Option 2 for the supported list.\n";
}

void selectFromMenu(const vector<Polymer>& db) {
    cout << "\n--- Select a Polymer ---\n";
    for (size_t i = 0; i < db.size(); ++i) {
        cout << (i + 1) << ". " << db[i].name << "\n";
    }
    cout << "Enter number (1-" << db.size() << "): ";

    int index;
    cin >> index;

    if (index >= 1 && index <= static_cast<int>(db.size())) {
        displayPolymer(db[index - 1]);
    } else {
        cout << "Invalid selection.\n";
    }
}

void listByClassification(const vector<Polymer>& db) {
    int typeChoice;
    cout << "\n--- Classify Polymers ---\n";
    cout << "1. Thermoplastic Polymers\n";
    cout << "2. Thermosetting Polymers\n";
    cout << "Enter choice (1 or 2): ";
    cin >> typeChoice;

    string filter = (typeChoice == 1) ? "Thermoplastic" : (typeChoice == 2) ? "Thermosetting" : "";
    if (filter.empty()) {
        cout << "Invalid choice.\n";
        return;
    }

    cout << "\n" << filter << " Polymers:\n";
    for (const auto& p : db) {
        if (p.type == filter) {
            cout << " - " << p.name << " (" << p.fullName << ")\n";
        }
    }
}

int main() {
    vector<Polymer> polymers = loadPolymers();
    int choice;

    do {
        cout << "\n======================================================\n";
        cout << "          POLYMER IDENTIFICATION SYSTEM (C++)         \n";
        cout << "======================================================\n";
        cout << "1. Enter Polymer Name to Identify\n";
        cout << "2. Choose Polymer from List (1 - 10)\n";
        cout << "3. View by Classification (Thermoplastic / Thermosetting)\n";
        cout << "4. Exit\n";
        cout << "Enter your choice (1-4): ";
        cin >> choice;

        switch (choice) {
            case 1:
                searchByName(polymers);
                break;
            case 2:
                selectFromMenu(polymers);
                break;
            case 3:
                listByClassification(polymers);
                break;
            case 4:
                cout << "Exiting program.\n";
                break;
            default:
                cout << "Invalid choice. Please enter 1-4.\n";
        }
    } while (choice != 4);

    return 0;
}
