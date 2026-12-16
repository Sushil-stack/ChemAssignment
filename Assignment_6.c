#include <stdio.h>

int main() {
    double wavelength_um;   // Wavelength in micrometres (µm)
    double wavelength_m;    // Wavelength in metres (m)
    double wavelength_cm;   // Wavelength in centimetres (cm)
    double frequency;       // Frequency in Hertz (Hz)
    double wavenumber_cm;   // Wavenumber in cm^-1 (standard IR spectroscopy unit)
    double wavenumber_m;    // Wavenumber in m^-1 (SI unit)

    // Speed of light in vacuum (m/s)
    const double c = 2.99792458e8;

    printf("=====================================================\n");
    printf("     IR SPECTROSCOPY: WAVELENGTH CONVERTER (C)       \n");
    printf("=====================================================\n");

    // 1. Accept wavelength in micrometres
    printf("Enter wavelength in micrometres (um): ");
    if (scanf("%lf", &wavelength_um) != 1 || wavelength_um <= 0) {
        printf("Error: Please enter a valid positive number for wavelength.\n");
        return 1;
    }

    // 2. Unit conversions
    // 1 micrometre (um) = 10^-6 metres (m)
    // 1 micrometre (um) = 10^-4 centimetres (cm)
    wavelength_m = wavelength_um * 1e-6;
    wavelength_cm = wavelength_um * 1e-4;

    // 3. Calculate Frequency (nu = c / lambda)
    frequency = c / wavelength_m;

    // 4. Calculate Wavenumber (nu_bar = 1 / lambda)
    wavenumber_cm = 1.0 / wavelength_cm;   // Standard IR unit: cm^-1
    wavenumber_m  = 1.0 / wavelength_m;    // SI unit: m^-1

    // 5. Display Results
    printf("\n--- Conversion Results ---\n");
    printf("Input Wavelength   : %.4f um (%.4e m)\n", wavelength_um, wavelength_m);
    printf("Frequency (v)      : %.4e Hz\n", frequency);
    printf("Wavenumber (v_bar) : %.2f cm^-1  (Standard IR unit)\n", wavenumber_cm);
    printf("Wavenumber (SI)    : %.4e m^-1\n", wavenumber_m);
    printf("=====================================================\n");

    return 0;
}
