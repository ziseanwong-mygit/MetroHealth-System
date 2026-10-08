#ifndef CSV_PARSER_HPP
#define CSV_PARSER_HPP

#include "DynamicArray.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <chrono>
#include <iomanip>

using namespace std;

struct LoadPerformance {
    int recordsLoaded;
    double executionTimeUs;
    double executionTimeMs;
    double averageTimePerRecordUs;
    size_t memoryFootprintBytes;
    size_t pointerOverheadBytes;

    LoadPerformance()
        : recordsLoaded(0),
          executionTimeUs(0.0),
          executionTimeMs(0.0),
          averageTimePerRecordUs(0.0),
          memoryFootprintBytes(0),
          pointerOverheadBytes(0) {}
};

inline bool loadCSV(
    const string& filename,
    DynamicArray& arr,
    LoadPerformance& performance
) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Error: Could not open file " << filename << endl;
        return false;
    }

    string line;
    // Skip CSV header
    if (!getline(file, line)) {
        return false;
    }

    int recordCount = 0;
    auto startTime = chrono::high_resolution_clock::now();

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
        arr.pushBack(p);
        recordCount++;
    }

    auto endTime = chrono::high_resolution_clock::now();
    chrono::duration<double, micro> elapsed = endTime - startTime;

    performance.recordsLoaded = recordCount;
    performance.executionTimeUs = elapsed.count();
    performance.executionTimeMs = performance.executionTimeUs / 1000.0;
    performance.averageTimePerRecordUs =
        (recordCount > 0) ? (performance.executionTimeUs / recordCount) : 0.0;

    // Allocated heap buffer (capacity * sizeof(Patient)) + container header
    performance.memoryFootprintBytes =
        sizeof(DynamicArray) +
        static_cast<size_t>(arr.getCapacity()) * sizeof(Patient);

    // Contiguous dynamic array elements do not have pointer overhead (0 bytes)
    performance.pointerOverheadBytes = 0;

    file.close();
    return true;
}

// Backwards-compatible overload
inline bool loadCSV(const string& filename, DynamicArray& arr) {
    LoadPerformance dummy;
    return loadCSV(filename, arr, dummy);
}

inline void printLoadPerformanceComparison(
    const LoadPerformance& facilityA,
    const LoadPerformance& facilityB,
    const LoadPerformance& facilityC
) {
    int totalRecords =
        facilityA.recordsLoaded +
        facilityB.recordsLoaded +
        facilityC.recordsLoaded;

    double totalTimeUs =
        facilityA.executionTimeUs +
        facilityB.executionTimeUs +
        facilityC.executionTimeUs;

    double totalTimeMs =
        facilityA.executionTimeMs +
        facilityB.executionTimeMs +
        facilityC.executionTimeMs;

    size_t totalMemory =
        facilityA.memoryFootprintBytes +
        facilityB.memoryFootprintBytes +
        facilityC.memoryFootprintBytes;

    size_t totalPointerOverhead =
        facilityA.pointerOverheadBytes +
        facilityB.pointerOverheadBytes +
        facilityC.pointerOverheadBytes;

    double overallAverageTime =
        totalRecords > 0
            ? totalTimeUs / totalRecords
            : 0.0;

    cout << "\n====================================================================================================================\n";
    cout << "                                       DYNAMIC ARRAY DATA LOADING PERFORMANCE\n";
    cout << "====================================================================================================================\n";

    cout << left
         << setw(20) << "Dataset"
         << right
         << setw(12) << "Records"
         << setw(15) << "Time (us)"
         << setw(15) << "Time (ms)"
         << setw(20) << "Avg/Record (us)"
         << setw(16) << "Memory (B)"
         << setw(16) << "Pointer O/H"
         << "\n";

    cout << "--------------------------------------------------------------------------------------------------------------------\n";

    cout << left
         << setw(20) << "Facility A"
         << right
         << setw(12) << facilityA.recordsLoaded
         << fixed << setprecision(2)
         << setw(15) << facilityA.executionTimeUs
         << setw(15) << facilityA.executionTimeMs
         << setw(20) << facilityA.averageTimePerRecordUs
         << setw(16) << facilityA.memoryFootprintBytes
         << setw(16) << facilityA.pointerOverheadBytes
         << "\n";

    cout << left
         << setw(20) << "Facility B"
         << right
         << setw(12) << facilityB.recordsLoaded
         << fixed << setprecision(2)
         << setw(15) << facilityB.executionTimeUs
         << setw(15) << facilityB.executionTimeMs
         << setw(20) << facilityB.averageTimePerRecordUs
         << setw(16) << facilityB.memoryFootprintBytes
         << setw(16) << facilityB.pointerOverheadBytes
         << "\n";

    cout << left
         << setw(20) << "Facility C"
         << right
         << setw(12) << facilityC.recordsLoaded
         << fixed << setprecision(2)
         << setw(15) << facilityC.executionTimeUs
         << setw(15) << facilityC.executionTimeMs
         << setw(20) << facilityC.averageTimePerRecordUs
         << setw(16) << facilityC.memoryFootprintBytes
         << setw(16) << facilityC.pointerOverheadBytes
         << "\n";

    cout << "--------------------------------------------------------------------------------------------------------------------\n";

    cout << left
         << setw(20) << "TOTAL / OVERALL"
         << right
         << setw(12) << totalRecords
         << fixed << setprecision(2)
         << setw(15) << totalTimeUs
         << setw(15) << totalTimeMs
         << setw(20) << overallAverageTime
         << setw(16) << totalMemory
         << setw(16) << totalPointerOverhead
         << "\n";

    cout << "====================================================================================================================\n";
    cout << " Append Complexity : Amortized O(1) per patient using geometric doubling\n";
    cout << "====================================================================================================================\n";
}

#endif