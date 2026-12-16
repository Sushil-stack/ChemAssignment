#include <stdio.h>

int main() {
    double absorbance;        // A (dimensionless)
    double molarAbsorptivity; // epsilon (L / (mol * cm))
    double pathLength;        // l (cm)
    double concentration;     // c (mol / L or M)

    printf("==========================================================\n");
    printf("     UV SPECTROSCOPY: BEER-LAMBERT LAW CALCULATOR (C)     \n");
    printf("==========================================================\n");

    // 1. Accept Absorbance (A)
    printf("Enter Absorbance (A): ");
    if (scanf("%lf", &absorbance) != 1 || absorbance < 0) {
        printf("Error: Absorbance must be a non-negative number.\n");
        return 1;
    }

    // 2. Accept Molar Absorptivity (epsilon)
    printf("Enter Molar Absorptivity (epsilon in L mol^-1 cm^-1): ");
    if (scanf("%lf", &molarAbsorptivity) != 1 || molarAbsorptivity <= 0) {
        printf("Error: Molar absorptivity must be greater than 0.\n");
        return 1;
    }

    // 3. Accept Path Length (l)
    printf("Enter Path Length (l in cm): ");
    if (scanf("%lf", &pathLength) != 1 || pathLength <= 0) {
        printf("Error: Path length must be greater than 0.\n");
        return 1;
    }

    // 4. Calculate Concentration: c = A / (epsilon * l)
    concentration = absorbance / (molarAbsorptivity * pathLength);

    // 5. Display Results
    printf("\n--- Quantitative Analysis Results ---\n");
    printf("Absorbance (A)         : %.4f\n", absorbance);
    printf("Molar Absorptivity (e) : %.4f L mol^-1 cm^-1\n", molarAbsorptivity);
    printf("Path Length (l)        : %.4f cm\n", pathLength);
    printf("Concentration (c)      : %.6e mol/L (M)\n", concentration);
    printf("Concentration (mM)     : %.6f mmol/L (mM)\n", concentration * 1000.0);

    // Linearity note for UV spectroscopy lab accuracy
    if (absorbance > 1.0) {
        printf("\n[Lab Note] Absorbance > 1.0: Beer-Lambert Law may deviate from linearity at high concentrations.\n");
    }

    printf("==========================================================\n");

    return 0;
}
