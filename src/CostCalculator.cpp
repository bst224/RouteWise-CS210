#pragma once

// Turns miles into gas used, gas cost and driving time.
// The settings can be changed, but they must stay above 0.
class CostCalculator {
public:
    double getGasPrice() const { return gasPrice; }
    double getMpg() const { return mpg; }
    double getSpeed() const { return speed; }

    // Each setter returns false and keeps the old value if the new one isn't above 0.
    bool setGasPrice(double value) { return setPositive(gasPrice, value); }
    bool setMpg(double value) { return setPositive(mpg, value); }
    bool setSpeed(double value) { return setPositive(speed, value); }

    double gallons(double miles) const {
        return miles / mpg;
    }

    double gasCost(double miles) const {
        return gallons(miles) * gasPrice;
    }

    double minutes(double miles) const {
        return miles / speed * 60;
    }

private:
    double gasPrice = 4.50;   // dollars per gallon
    double mpg = 20;          // miles per gallon
    double speed = 30;        // average miles per hour

    static bool setPositive(double& setting, double value) {
        if (value <= 0) {
            return false;
        }
        setting = value;
        return true;
    }
};
