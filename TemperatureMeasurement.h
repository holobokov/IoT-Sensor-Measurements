//
// Created by Alexandr on 29/12/2025.
//

#ifndef TEMPERATUREMEASUREMENT_H
#define TEMPERATUREMEASUREMENT_H

#include <string>
#include <sstream>

struct Date {
    int year, month, day;
    std::string date;

    Date(): year(2026), month(1), day(1) {
        toString();
    }

    Date(int year, int month, int day): year(year), month(month), day(day) {
        toString();
    }

    Date(const std::string &date): date(date) {
        fromString();
    }

    void toString() {
        std::stringstream ss;
        ss << year << "-" << (month < 10 ? "0" : "") << month << "-" << (day < 10 ? "0" : "") << day;
        date = ss.str();
    }

    void fromString() {
        char help;
        std::stringstream ss(date);

        ss >> year >> help >> month >> help >> day;
    }

    friend std::ostream &operator<<(std::ostream &os, const Date &d) {
        os << d.date;
        return os;
    }
};


class TemperatureMeasurement {
private:
    double temperature;
    std::string location;
    Date measurementDate;

public:
    //konstruktor bezargumentowy
    TemperatureMeasurement(): temperature(0.0), location("Brak"), measurementDate() {
    }

    //konstruktor wieloargumentowy
    TemperatureMeasurement(double temp, const std::string &loc, int y, int m, int d): temperature(temp), location(loc),
        measurementDate(y, m, d) {
    }

    //zapisywanie elementu do pliku
    void saveToJSON(std::ofstream &ofs) {
        ofs << "    {";
        ofs << "\"temp\": " << temperature << ",    ";
        ofs << "\"location\": \"" << location << "\",   ";
        ofs << "\"date\": \"" << measurementDate.date << "\"";
        ofs << "}";
    }

    //załadowanie elementu z listy
    void loadFromJSON(std::string &line) {
        //szukamy temperature
        size_t pos = line.find("\"temp\":");
        if (pos != std::string::npos) {
            std::string textFragment = line.substr(pos + 7);
            temperature = std::stod(textFragment);
        }

        //szukamy lokalizacji
        pos = line.find("\"location\":");
        if (pos != std::string::npos) {
            size_t start = line.find('"', pos + 11) + 1;
            size_t end = line.find('"', start);
            location = line.substr(start, end - start);
        }

        //szukamy daty
        pos = line.find("\"date\":");
        if (pos != std::string::npos) {
            size_t start = line.find('"', pos + 7) + 1;
            size_t end = line.find('"', start);
            measurementDate = Date(line.substr(start, end - start));
        }
    }

    //operator strumieniowy
    friend std::ostream &operator<<(std::ostream &os, const TemperatureMeasurement &tm) {
        os << tm.temperature << ", " << tm.location << ", " << tm.measurementDate << ",\n";
        return os;
    }

    // ====== gettery =======

    double getTemp() const {
        return temperature;
    }

    std::string getLocation() const {
        return location;
    }

    std::string getDate() const {
        return measurementDate.date;
    }

    int getDay() const {
        return measurementDate.day;
    }

    int getMonth() const {
        return measurementDate.month;
    }

    int getYear() const {
        return measurementDate.year;
    }
};


#endif //TEMPERATUREMEASUREMENT_H
