#include <stdio.h>

// Structure to represent an IR absorption frequency range and its functional group
typedef struct {
    double minWavenumber;
    double maxWavenumber;
    const char *functionalGroup;
    const char *bondType;
    const char *appearance;
} IRRange;

// Array of IR spectroscopy absorption ranges (Extension: multiple ranges)
const IRRange irDatabase[] = {
    {3200.0, 3600.0, "O-H (Alcohol / Phenol)",        "O-H Stretch",        "Strong, broad"},
    {3300.0, 3500.0, "N-H (Amine / Amide)",           "N-H Stretch",        "Medium, sharp (1 or 2 bands)"},
    {2500.0, 3300.0, "O-H (Carboxylic Acid)",         "O-H Stretch",        "Very broad, overlaps C-H"},
    {2850.0, 3000.0, "C-H (Alkane / sp3 Carbon)",     "C-H Stretch",        "Medium to strong"},
    {3000.0, 3100.0, "C-H (Alkene / Aromatic sp2)",   "C-H Stretch",        "Medium"},
    {2100.0, 2260.0, "C≡C (Alkyne) / C≡N (Nitrile)",  "Triple Bond Stretch","Weak to medium, sharp"},
    {1680.0, 1750.0, "C=O (Carbonyl: Ketone/Aldehyde/Ester/Acid)", "C=O Stretch", "Very strong, sharp (near 1700 cm^-1)"},
    {1600.0, 1680.0, "C=C (Alkene)",                  "C=C Stretch",        "Weak to medium"},
    {1000.0, 1300.0, "C-O (Alcohol / Ether / Ester)", "C-O Stretch",        "Strong (Fingerprint region)"}
};

const int DB_SIZE = sizeof(irDatabase) / sizeof(irDatabase[0]);

// Function to identify functional group(s) from a given peak wavenumber
void identifyPeak() {
    double peak;
    int found = 0;

    printf("\nEnter IR absorption peak wavenumber (in cm^-1): ");
    if (scanf("%lf", &peak) != 1 || peak <= 0) {
        printf("Error: Please enter a valid positive wavenumber.\n");
        while (getchar() != '\n'); // Clear invalid input buffer
        return;
    }

    printf("\n--- Identification Results for %.2f cm^-1 ---\n", peak);

    for (int i = 0; i < DB_SIZE; i++) {
        if (peak >= irDatabase[i].minWavenumber && peak <= irDatabase[i].maxWavenumber) {
            printf("Match %d:\n", ++found);
            printf("  Functional Group : %s\n", irDatabase[i].functionalGroup);
            printf("  Bond Vibration   : %s\n", irDatabase[i].bondType);
            printf("  Typical Range    : %.0f - %.0f cm^-1\n", irDatabase[i].minWavenumber, irDatabase[i].maxWavenumber);
            printf("  Peak Appearance  : %s\n", irDatabase[i].appearance);
        }
    }

    if (found == 0) {
        if (peak >= 400.0 && peak < 1500.0) {
            printf("Peak lies in the Fingerprint Region (400 - 1500 cm^-1).\n");
            printf("Complex bending vibrations occur here; specific group assignment requires reference spectra.\n");
        } else {
            printf("No standard functional group matched for %.2f cm^-1 in the reference table.\n", peak);
        }
    }
}

// Function to display the full IR reference chart
void displayReferenceTable() {
    printf("\n================================================================================\n");
    printf("                     IR SPECTROSCOPY REFERENCE TABLE (cm^-1)                    \n");
    printf("================================================================================\n");
    printf("%-18s | %-38s | %-20s\n", "Range (cm^-1)", "Probable Functional Group", "Appearance");
    printf("--------------------------------------------------------------------------------\n");

    for (int i = 0; i < DB_SIZE; i++) {
        printf("%6.0f - %-9.0f | %-38s | %-20s\n",
               irDatabase[i].minWavenumber,
               irDatabase[i].maxWavenumber,
               irDatabase[i].functionalGroup,
               irDatabase[i].appearance);
    }
    printf("================================================================================\n");
}

int main() {
    int choice;

    do {
        printf("\n======================================================\n");
        printf("     ASSIGNMENT 8: IR FUNCTIONAL GROUP IDENTIFIER     \n");
        printf("======================================================\n");
        printf("1. Identify Functional Group from IR Peak (cm^-1)\n");
        printf("2. View Full IR Absorption Reference Table\n");
        printf("3. Exit\n");
        printf("Enter your choice (1-3): ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number (1-3).\n");
            while (getchar() != '\n');
            continue;
        }

        switch (choice) {
            case 1:
                identifyPeak();
                break;
            case 2:
                displayReferenceTable();
                break;
            case 3:
                printf("Exiting program. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please select 1, 2, or 3.\n");
        }
    } while (choice != 3);

    return 0;
}
