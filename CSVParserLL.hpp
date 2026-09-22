#ifndef CSV_PARSER_LL_HPP
#define CSV_PARSER_LL_HPP

#include "SinglyLinkedList.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

using namespace std;

inline bool loadCSV_LL(const string& filename, SinglyLinkedList& list) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Error: Could not open file " << filename << endl;
        return false;
    }

    string line;
    if (!getline(file, line)) {
        return false;
    }

    while (getline(file, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty()) continue;

        stringstream ss(line);
        string token;
        Patient p;

        getline(ss, p.patientID, ',');

        getline(ss, token, ',');
        p.age = stoi(token);

        getline(ss, p.careType, ',');

        getline(ss, token, ',');
        p.lengthOfStay = stoi(token);

        getline(ss, token, ',');
        p.baseCostPerHour = stod(token);

        getline(ss, token, ',');
        p.visitsPerYear = stoi(token);

        p.computeDerived();
        list.pushBack(p); 
    }

    file.close();
    return true;
}

#endif