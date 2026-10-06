#ifndef SEARCHING_ARRAY_HPP
#define SEARCHING_ARRAY_HPP

#include "DynamicArray.hpp"
#include "Patient.hpp"
#include <iostream>
#include <iomanip>
#include <string>
#include <chrono>
#include <cmath>

using namespace std;

struct SearchResultArray {
    DynamicArray matches;
    int comparisons;
    double executionTimeUs;
    size_t memoryFootprintBytes;
    size_t pointerOverheadBytes;
    string algorithmName;
    string timeComplexity;
    string spaceComplexity;

    SearchResultArray()
        : comparisons(0), executionTimeUs(0.0), memoryFootprintBytes(0), pointerOverheadBytes(0),
          algorithmName(""), timeComplexity("O(N)"), spaceComplexity("O(1)") {}

    // Calculate Memory Footprint and Pointer Overhead in bytes
    void calculateMetrics(){
        memoryFootprintBytes = sizeof(DynamicArray) + (size_t)matches.getCapacity() * sizeof(Patient);
        pointerOverheadBytes = 0;
    }
};

// Linear Search (Unsorted)
inline SearchResultArray linearSearchByID(const DynamicArray& arr, const string& targetID){
    SearchResultArray result;
    result.algorithmName = "Array Linear Search (Unsorted)";
    result.timeComplexity = "O(N)";
    result.spaceComplexity = "O(1)";
    
    //Start timer
    auto startTime = chrono::high_resolution_clock::now();

    for(int i = 0; i < arr.getSize(); i++){
        result.comparisons++;
        
        if (arr[i].patientID == targetID){
            result.matches.pushBack(arr[i]);
            break;
        }
    }

    //Stop timer
    auto endTime = chrono::high_resolution_clock::now();
    chrono::duration<double, micro> elapsed = endTime - startTime;
    result.executionTimeUs = elapsed.count();

    result.calculateMetrics();
    return result;
}

//Binary Search (Sorted)
inline SearchResultArray binarySearchByID(const DynamicArray& arr, const string& targetID){
    
    SearchResultArray result;
    result.algorithmName = "Array Binary Search (Sorted)";
    result.timeComplexity = "O(log N)";
    result.spaceComplexity = "O(1)";

    //Start timer
    auto startTime = chrono::high_resolution_clock::now();
    
    int low = 0;
    int high = arr.getSize() - 1;

    while (low <= high) {
        int mid = low + (high - low) /2;
        result.comparisons++;

        if (arr[mid].patientID == targetID) {
            result.matches.pushBack(arr[mid]);
            break;
        } else if (arr[mid].patientID < targetID) {
            low = mid +1;
        } else {
            high = mid - 1;
        }
    }

    //Stop timer
    auto endTime = chrono::high_resolution_clock::now();
    chrono::duration<double, micro> elapsed = endTime - startTime;
    result.executionTimeUs = elapsed.count();

    result.calculateMetrics();
    return result;
}

// Linear Search by CareType (Unsorted)
inline SearchResultArray linearSearchByCareType(const DynamicArray& arr, const string& targetCareType){
    SearchResultArray result;
    result.algorithmName = "Array Linear Search by Care Type (Unsorted)";
    result.timeComplexity = "O(N)";
    result.spaceComplexity = "O(1)";

    //Start timer
    auto startTime = chrono::high_resolution_clock::now();

    for (int i = 0; i < arr.getSize(); i++){
        result.comparisons++;
        if (arr[i].careType == targetCareType){
            result.matches.pushBack(arr[i]);
        }
    }
    
    //Stop timer
    auto endTime = chrono::high_resolution_clock::now();
    chrono::duration<double, micro> elapsed = endTime - startTime;
    result.executionTimeUs = elapsed.count();
    
    result.calculateMetrics();
    return result;
}

// Linear Search by AgeGroup (Unsorted)
inline SearchResultArray linearSearchByAgeGroup(const DynamicArray& arr, AgeGroup targetGroup){
    SearchResultArray result;
    result.algorithmName = "Array Linear Search by Age Group (Unsorted)";
    result.timeComplexity = "O(N)";
    result.spaceComplexity = "O(1)";

    //Start timer
    auto startTime = chrono::high_resolution_clock::now();

    for(int i = 0; i < arr.getSize(); i++){
        result.comparisons++;
        if(arr[i].ageGroup == targetGroup) {
            result.matches.pushBack(arr[i]);
        }
    }

    //Stop timer
    auto endTime = chrono::high_resolution_clock::now();
    chrono::duration<double, micro> elapsed = endTime - startTime;
    result.executionTimeUs = elapsed.count();

    result.calculateMetrics();
    return result;
}

// Jump Search by AgeGroup (Sorted)
inline SearchResultArray jumpSearchByAgeGroup(const DynamicArray& arr, AgeGroup targetGroup){
    SearchResultArray result;
    result.algorithmName = "Array Jump Search by Age Group (Sorted)";
    result.timeComplexity = "O(sqrt(N))";
    result.spaceComplexity = "O(1)";

    //Start timer
    auto startTime = chrono::high_resolution_clock::now();

    int n = arr.getSize();
    if (n == 0){
        auto endTime = chrono::high_resolution_clock::now();
        chrono::duration<double, micro> elapsed = endTime - startTime;
        result.executionTimeUs = elapsed.count();
        return result;
    }

    int step = static_cast<int>(sqrt(n));
    int prev = 0;

    // Jump phase: jumping to find the block where targetGroup might be
    while (prev < n) {
        int checkIdx = (step < n) ? step - 1 : n - 1;
        result.comparisons++;
        if(arr[checkIdx].ageGroup >= targetGroup) {
            break;
        }
        prev = step;
        step += static_cast<int>(sqrt(n));
    }

    // Linear search phase: scan forward from prev to collect all matches
    for(int i = prev; i < n; i++){
        result.comparisons++;
        if (arr[i].ageGroup == targetGroup) {
            result.matches.pushBack(arr[i]);
        } else if(arr[i].ageGroup > targetGroup) {
            break;
        }
    }
    
    //Stop timer
    auto endTime = chrono::high_resolution_clock::now();
    chrono::duration<double, micro> elapsed = endTime - startTime;
    result.executionTimeUs = elapsed.count();

    result.calculateMetrics();
    return result;
}

// Linear Search by Visit Duration Threshold (Unsorted)
inline SearchResultArray linearSearchByStayThreshold(const DynamicArray& arr, int minHours){
    SearchResultArray result;
    result.algorithmName = "Array Linear Search by Stay Threshold (Unsorted)";
    result.timeComplexity = "O(N)";
    result.spaceComplexity = "O(1)";

    //Start timer
    auto startTime = chrono::high_resolution_clock::now();

    for(int i = 0; i < arr.getSize(); i++){
        result.comparisons++;
        if(arr[i].lengthOfStay > minHours) {
            result.matches.pushBack(arr[i]);
        }
    }

    //Stop timer
    auto endTime = chrono::high_resolution_clock::now();
    chrono::duration<double, micro> elapsed = endTime - startTime;
    result.executionTimeUs = elapsed.count();

    result.calculateMetrics();
    return result;
}

// Jump Search by Visit Duration Threshold (Sorted)
inline SearchResultArray jumpSearchByStayThreshold(const DynamicArray& arr, int minHours){
    SearchResultArray result;
    result.algorithmName = "Array Jump Search by Stay Threshold (Sorted)";
    result.timeComplexity = "O(sqrt(N))";
    result.spaceComplexity = "O(1)";

    //Start timer
    auto startTime = chrono::high_resolution_clock::now();

    int n = arr.getSize();
    if (n == 0){
        auto endTime = chrono::high_resolution_clock::now();
        chrono::duration<double, micro> elapsed = endTime - startTime;
        result.executionTimeUs = elapsed.count();
        return result;
    }

    int step = static_cast<int>(sqrt(n));
    int prev = 0;

    // Jump phase: jumping to find the block where length exceeds minHours
    while (prev < n) {
        int checkIdx = (step < n) ? step - 1 : n - 1;
        result.comparisons++;
        if(arr[checkIdx].lengthOfStay > minHours) {
            break;
        }
        prev = step;
        step += static_cast<int>(sqrt(n));
    }

    // Linear search phase: scan forward from prev to collect all matches
    for(int i = prev; i < n; i++){
        result.comparisons++;
        if (arr[i].lengthOfStay > minHours) {
            result.matches.pushBack(arr[i]);
        }
    }
    
    //Stop timer
    auto endTime = chrono::high_resolution_clock::now();
    chrono::duration<double, micro> elapsed = endTime - startTime;
    result.executionTimeUs = elapsed.count();

    result.calculateMetrics();
    return result;
}

// Linear Search by Total Cost Range (Unsorted)
inline SearchResultArray linearSearchByTotalCostRange(const DynamicArray& arr, double minCost, double maxCost){
    SearchResultArray result;
    result.algorithmName = "Array Linear Search by Cost Range (Unsorted)";
    result.timeComplexity = "O(N)";
    result.spaceComplexity = "O(1)";

    //Start Timer
    auto startTime = chrono::high_resolution_clock::now();

    for(int i = 0; i < arr.getSize(); i++){
        result.comparisons++;
        if(arr[i].totalCost >= minCost && arr[i].totalCost <= maxCost){
            result.matches.pushBack(arr[i]);
        }
    }

    //Stop Timer
    auto endTime = chrono::high_resolution_clock::now();
    chrono::duration<double, micro> elapsed = endTime - startTime;
    result.executionTimeUs = elapsed.count();

    result.calculateMetrics();
    return result;
}

// Jump Search by Total Cost Range (Sorted)
inline SearchResultArray jumpSearchByTotalCostRange(const DynamicArray& arr, double minCost, double maxCost){
    SearchResultArray result;
    result.algorithmName = "Array Jump Search by Cost Range (Sorted)";
    result.timeComplexity = "O(sqrt(N))";
    result.spaceComplexity = "O(1)";

    //Start Timer
    auto startTime = chrono::high_resolution_clock::now();

    int n = arr.getSize();
    if (n == 0){
        auto endTime = chrono::high_resolution_clock::now();
        chrono::duration<double, micro> elapsed = endTime - startTime;
        result.executionTimeUs = elapsed.count();
        return result;
    }

    int step = static_cast<int>(sqrt(n));
    int prev = 0;

    // Jump phase: jumping to find the block where totalCost exceeds maxCost
    while (prev < n) {
        int checkIdx = (step < n) ? step - 1 : n - 1;
        result.comparisons++;
        if(arr[checkIdx].totalCost >= minCost) {
            break;
        }
        prev = step;
        step += static_cast<int>(sqrt(n));
    }

    // Linear search phase: scan forward from previous to collect all matches
    for(int i = prev; i < n; i++){
        result.comparisons++;
        if (arr[i].totalCost >= minCost && arr[i].totalCost <= maxCost) {
            result.matches.pushBack(arr[i]);
        } else if (arr[i].totalCost > maxCost) {
            break;
        }
    }

    //Stop Timer
    auto endTime = chrono::high_resolution_clock::now();
    chrono::duration<double, micro> elapsed = endTime - startTime;
    result.executionTimeUs = elapsed.count();

    result.calculateMetrics();
    return result;
}

// Helper function to display result in console
inline void printSearchResults(const SearchResultArray& result, const string& queryDescription, int displayLimit = 15) {
    cout << "\n==================================================================================================\n";
    cout << "                                    PATIENT SEARCH RESULTS                                        \n";
    cout << "==================================================================================================\n";
    cout << left << setw(22) << "Query:"               << queryDescription << "\n";
    cout << left << setw(22) << "Total Matches Found:" << result.matches.getSize() << "\n";
    cout << "--------------------------------------------------------------------------------------------------\n";

    if(result.matches.getSize() == 0){
        cout << "No records found.  \n";
        cout << "==================================================================================================\n";
        return;
    }

    // Display Table Header
    cout << left << setw(12) << "Patient ID" << right << setw(6) << "Age"
         << left << setw(20) << " Care Type" << right << setw(10) << "Stay(hrs)"
         << setw(14) << "Rate(MYR)" << setw(10) << "Visits" << setw(16) << "Total Cost(MYR)" << "\n";
    cout << "--------------------------------------------------------------------------------------------------\n";

    // Display Patients
    int count = (result.matches.getSize() < displayLimit) ? result.matches.getSize() : displayLimit;

    for (int i = 0; i < count; i++) {
        const Patient& p = result.matches[i];
        cout << left << setw(12) << p.patientID << right << setw(6) << p.age
             << " " << left << setw(18) << p.careType << right << setw(10) << p.lengthOfStay
             << fixed << setprecision(2) << setw(14) << p.baseCostPerHour
             << setw(10) << p.visitsPerYear << setw(16) << p.totalCost << "\n";
    }
    
    if (result.matches.getSize() > displayLimit) {
        cout << "... and " << result.matches.getSize() - displayLimit << " more records" << "\n";
    }
    
    cout << "==================================================================================================\n";
}

#endif