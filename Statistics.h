//
// Created by Alexandr on 22/01/2026.
//

#ifndef STATISTICS_H
#define STATISTICS_H

#include "ForwardList.h"
#include "TemperatureMeasurement.h"
#include <iomanip>
#include <cmath>


class Statistics {
private:
    double mean;
    double variance;
    double max;
    double min;
    int count;
public:
    //konstruktor bezargumentowy
    Statistics(): mean(0), variance(0), max(0), min(0), count(0) {}

    //konstruktor wieloargumentowy
    Statistics(double mean, double variance, double max, double min, int count): mean(mean), variance(variance), max(max), min(min), count(count) {}

    Statistics(ForwardList<TemperatureMeasurement>& list) {
        calculateStatistics(list);
    }

    //metoda główna obliczająca statystykę
    void calculateStatistics(ForwardList<TemperatureMeasurement>& list) {
        //dla średniej i warjancji
        double sum = 0.0;
        double sumSq = 0.0;

        double minTemp = std::numeric_limits<double>::max(); // maksymalna mozliwa wartość
        double maxTemp = std::numeric_limits<double>::min(); // minimalna mozliwa wartość

        count = 0;

        //jednokrotne przejście przez liste O(N)
        list.forEach([&](TemperatureMeasurement& m) {
            double val = m.getTemp();

            sum += val;
            sumSq += val * val;

            if (val < minTemp) minTemp = val;
            if (val > maxTemp) maxTemp = val;

            count++;
        });

        //obliczenia końcowe
        if (count > 0) {
            mean = sum / count;
            variance = sumSq / count - mean * mean;
            min = minTemp;
            max = maxTemp;
        }
    }

    //wyświetlanie statystyki
    void printStatistics() {
        std::cout << "\n=== STATYSTYKA ===" << std::endl;
        std::cout << "Liczba pomiarow: " << count << std::endl;
        std::cout << std::fixed << std::setprecision(2); // Ustawienie 2 miejsc po przecinku
        std::cout << "Min:      " << min  << std::endl;
        std::cout << "Max:      " << max  << std::endl;
        std::cout << "Średnia:     " << mean  << std::endl;
        std::cout << "Wariancja: " << variance << std::endl;
        std::cout << "Odchylenie standardowe: " << sqrt(variance) << std::endl;
    }
};


#endif //STATISTICS_H
