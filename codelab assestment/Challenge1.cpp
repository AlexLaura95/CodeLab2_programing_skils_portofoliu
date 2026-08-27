#include <iostream>
#include <limits>
#include <cctype>
#include <iomanip>

// Constants based on given assumptions
const double FUEL_CONSUMPTION_PER_MILE = 9.66 / 100.0; // Litres per mile
const double CO2_PER_LITRE_DIESEL = 2.68; // kg
const double CO2_PER_LITRE_PETROL = 2.31; // kg

// Function to get and validate the distance travelled
double getDistance() {
    double distance;
    std::cout << "Enter the distance travelled (in miles): ";
    
    while (!(std::cin >> distance) || distance < 0) {
        std::cout << "Invalid input. Please enter a positive number for distance: ";
        std::cin.clear(); // Clear the error flag
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Discard bad input
    }
    return distance;
}

// Function to get and validate the fuel type
char getFuelType() {
    char fuel;
    std::cout << "Enter fuel type (P for Petrol, D for Diesel): ";
    
    while (true) {
        std::cin >> fuel;
        fuel = std::toupper(fuel); // Convert to uppercase for easier comparison
        
        if (fuel == 'P' || fuel == 'D') {
            return fuel;
        }
        
        std::cout << "Invalid input. Please enter 'P' for Petrol or 'D' for Diesel: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

// Function to calculate total CO2 emissions
double calculateEmissions(double distance, char fuelType) {
    double totalFuelUsed = distance * FUEL_CONSUMPTION_PER_MILE;
    
    if (fuelType == 'D') {
        return totalFuelUsed * CO2_PER_LITRE_DIESEL;
    } else {
        return totalFuelUsed * CO2_PER_LITRE_PETROL;
    }
}

int main() {
    std::cout << "--- Car Journey CO2 Emissions Calculator ---\n\n";
    
    double distance = getDistance();
    char fuelType = getFuelType();
    
    double totalCO2 = calculateEmissions(distance, fuelType);
    
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "\nResult:\n";
    std::cout << "Total CO2 Emissions for this journey: " << totalCO2 << " kg\n";
    
    return 0;
}