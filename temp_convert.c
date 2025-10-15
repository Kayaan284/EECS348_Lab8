/*
 * EECS 348 - Lab 8 (Task 2)
 * Single-run version: read value + source scale + target scale, convert, categorize, and exit.
 * Scales: C (Celsius), F (Fahrenheit), K (Kelvin).
 */

#include <stdio.h>
#include <ctype.h>

static double to_c(double v, char s) {
    switch (s) {
        case 'C': return v;
        case 'F': return (v - 32.0) * 5.0/9.0;
        case 'K': return v - 273.15;
        default:  return v; // Shouldn’t happen with validated input
    }
}

static double from_c(double c, char t) {
    switch (t) {
        case 'C': return c;
        case 'F': return c * 9.0/5.0 + 32.0;
        case 'K': return c + 273.15;
        default:  return c; // Shouldn’t happen with validated input
    }
}

static const char* category_from_c(double c) {
    if (c < 0.0)       return "Freezing";
    else if (c < 10.0) return "Cold";
    else if (c < 25.0) return "Comfortable";
    else if (c < 35.0) return "Hot";
    else               return "Extreme Heat";
}

int main(void) {
    double value;
    char src, dst;

    printf("Enter the temperature value: ");
    if (scanf("%lf", &value) != 1) {
        printf("Invalid numeric value.\n");
        return 1;
    }

    printf("Enter the original scale (C, F, or K): ");
    if (scanf(" %c", &src) != 1) {
        printf("Invalid scale.\n");
        return 1;
    }
    src = (char)toupper((unsigned char)src);
    if (src != 'C' && src != 'F' && src != 'K') {
        printf("Scale must be C, F, or K.\n");
        return 1;
    }
    if (src == 'K' && value < 0.0) {
        printf("Invalid input: Kelvin cannot be negative.\n");
        return 1;
    }

    printf("Enter the scale to convert to (C, F, or K): ");
    if (scanf(" %c", &dst) != 1) {
        printf("Invalid scale.\n");
        return 1;
    }
    dst = (char)toupper((unsigned char)dst);
    if (dst != 'C' && dst != 'F' && dst != 'K') {
        printf("Scale must be C, F, or K.\n");
        return 1;
    }

    double celsius = to_c(value, src);
    double converted = from_c(celsius, dst);

    printf("Converted temperature: %.2f %c\n", converted, dst);

    const char* cat = category_from_c(celsius); // categorize using °C thresholds
    printf("Temperature category: %s\n", cat);

    // Simple advisory text (not graded, but nice UX)
    if (cat[0] == 'F')       printf("Advisory: Wear a warm jacket and limit time outdoors.\n");
    else if (cat[0] == 'C')  printf("Advisory: Light layers are fine.\n");
    else if (cat[0] == 'H')  printf("Advisory: Drink plenty of water.\n");
    else                     printf("Advisory: Stay indoors, use A/C, and hydrate often.\n");

    return 0;
}