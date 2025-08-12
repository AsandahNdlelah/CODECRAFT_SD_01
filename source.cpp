#include <iostream>
#include <iomanip>
#include <cctype>   // for std::toupper

using namespace std;

class Temperature {
private:
    float celsius_;  // internal storage in °C

public:
    Temperature() : celsius_(0.0f) {}

    // Initialize from a value+unit. Returns false on invalid unit.
    bool setFrom(float value, char unit) {
        unit = toupper(static_cast<unsigned char>(unit));
        switch (unit) {
        case 'C':
            celsius_ = value;
            return true;
        case 'F':
            celsius_ = (value - 32.0f) * 5.0f / 9.0f;
            return true;
        case 'K':
            celsius_ = value - 273.15f;
            return true;
        default:
            return false;
        }
    }

    float toCelsius() const {
        return celsius_;
    }

    float toFahrenheit() const {
        return celsius_ * 9.0f / 5.0f + 32.0f;
    }

    float toKelvin() const {
        return celsius_ + 273.15f;
    }
};

int main() {
    float value;
    char unit;
    Temperature T;

    cout << "Enter temperature value: ";
    if (!(cin >> value)) {
        cerr << "Invalid number.\n";
        return 1;
    }

    cout << "Enter unit (C, F, or K): ";
    cin >> unit;

    if (!T.setFrom(value, unit)) {
        cerr << "Invalid unit. Please enter C, F, or K.\n";
        return 1;
    }

    cout << fixed << setprecision(2);
    cout << "Celsius:     " << T.toCelsius() << " °C\n";
    cout << "Fahrenheit:  " << T.toFahrenheit() << " °F\n";
    cout << "Kelvin:      " << T.toKelvin() << " K\n";

    return 0;
}