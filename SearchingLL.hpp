#ifndef SEARCHING_LL_HPP
#define SEARCHING_LL_HPP

#include "SinglyLinkedList.hpp"
#include "Patient.hpp"
#include <iostream>
#include <iomanip>
#include <string>
#include <chrono>

using namespace std;


struct SearchResultLL {
    SinglyLinkedList matches;
    int comparisons;
    double executionTimeUs;
    size_t memoryFootprintBytes;
    size_t pointerOverheadBytes;
    string algorithmName;

    SearchResultLL() 
        : comparisons(0), executionTimeUs(0.0), memoryFootprintBytes(0), pointerOverheadBytes(0), algorithmName("") {}

    // Calculate Memory Footprint and Pointer Overhead in bytes
    void calculateMetrics(){
        memoryFootprintBytes = sizeof(SinglyLinkedList) + (size_t)matches.getSize() * sizeof(Node);
        pointerOverheadBytes = (size_t)matches.getSize() * sizeof(Node*);
    }
};

// Linear Search by Patient ID (Unsorted)
inline SearchResultLL linearSearchByIDLL(const SinglyLinkedList& list, const string& targetID){
    SearchResultLL result;
    result.algorithmName = "Linked List Linear Search (Unsorted)";

    //Start timer
    auto startTime = chrono::high_resolution_clock::now();

    Node* current = list.getHead();
    while (current != nullptr){
        result.comparisons++;

        if (current -> data.patientID == targetID){
            result.matches.pushBack(current -> data);
            break;
        }
        current = current -> next;
    }

    //Stop timer
    auto endTime = chrono::high_resolution_clock::now();
    chrono::duration<double, micro> elapsed = endTime - startTime;
    result.executionTimeUs = elapsed.count();

    //Calculate Metrics
    result.calculateMetrics();
    return result;
}

// Search by Care Type (Unsorted)
inline SearchResultLL linearSearchByCareTypeLL(const SinglyLinkedList& list, const string& targetCareType){
    SearchResultLL result;
    result.algorithmName = "Linked List Linear Search by Care Type (Unsorted)";

    //Start timer
    auto startTime = chrono::high_resolution_clock::now();

    Node* current = list.getHead();
    while (current != nullptr){
        result.comparisons++;
        if(current -> data.careType == targetCareType){
            result.matches.pushBack(current -> data);
        }
        current = current -> next;
    }

    //Stop timer
    auto endTime = chrono::high_resolution_clock::now();
    chrono::duration<double, micro> elapsed = endTime - startTime;
    result.executionTimeUs = elapsed.count();

    //Calculate Metrics
    result.calculateMetrics();
    return result;
}

//Linear Search by Age Group (Unsorted)
inline SearchResultLL linearSearchByAgeGroupLL(const SinglyLinkedList& list, AgeGroup targetGroup){
    SearchResultLL result;
    result.algorithmName = "Linked List Linear Search by Age Group (Unsorted)";

    //Start timer
    auto startTime = chrono::high_resolution_clock::now();

    Node* current = list.getHead();
    while(current != nullptr){
        result.comparisons++;
        if(current -> data.ageGroup == targetGroup){
            result.matches.pushBack(current -> data);
        }
        current = current -> next;
    }

    //Stop timer
    auto endTime = chrono::high_resolution_clock::now();
    chrono::duration<double, micro> elapsed = endTime - startTime;
    result.executionTimeUs = elapsed.count();

    //Calculate Metrics
    result.calculateMetrics();
    return result;
}

// Linear Search by Age Group with Early Exit (Sorted)
inline SearchResultLL sortedLinearSearchByAgeGroupLL(const SinglyLinkedList& list, AgeGroup targetGroup){
    SearchResultLL result;
    result.algorithmName = "Linked List Linear Search by Age Group (Sorted)";
    
    //Start timer
    auto startTime = chrono::high_resolution_clock::now();

    Node* current = list.getHead();
    while(current != nullptr){
        result.comparisons++;
        if(current -> data.ageGroup == targetGroup){
            result.matches.pushBack(current -> data);
        } else if(current -> data.ageGroup > targetGroup){
            break;
        }
        current = current -> next;
    }

    //Stop timer
    auto endTime = chrono::high_resolution_clock::now();
    chrono::duration<double, micro> elapsed = endTime - startTime;
    result.executionTimeUs = elapsed.count();

    //Calculate Metrics
    result.calculateMetrics();
    return result;
}

// Linear Search by Visit Duration
inline SearchResultLL linearSearchByStayThresholdLL(const SinglyLinkedList& list, int minHours){
    SearchResultLL result;
    result.algorithmName = "Linked List Linear Search by Stay Threshold (Unsorted)";

    //Start timer
    auto startTime = chrono::high_resolution_clock::now();

    Node* current = list.getHead();
    while(current != nullptr){
        result.comparisons++;
        if(current -> data.lengthOfStay > minHours){
            result.matches.pushBack(current -> data);
        }
        current = current -> next;
    }

    //Stop timer
    auto endTime = chrono::high_resolution_clock::now();
    chrono::duration<double, micro> elapsed = endTime - startTime;
    result.executionTimeUs = elapsed.count();

    //Calculate Metrics
    result.calculateMetrics();
    return result;
}

// Linear Search by Visit Duration Threshold (Sorted)
inline SearchResultLL sortedLinearSearchByStayThresholdLL(const SinglyLinkedList& list, int minHours){
    SearchResultLL result;
    result.algorithmName = "Linked List Linear Search by Stay Threshold (Sorted)";

    //Start timer
    auto startTime = chrono::high_resolution_clock::now();

    //Find first node exceeds minHours
    Node* current = list.getHead();
    while (current != nullptr){
        result.comparisons++;
        if (current-> data.lengthOfStay > minHours){
            break;
        }
        current = current -> next;
    }

    //Collect all matches starting from the node found
    while (current != nullptr){
        result.matches.pushBack(current -> data);
        current = current -> next;
    }

    //Stop timer
    auto endTime = chrono::high_resolution_clock::now();
    chrono::duration<double, micro> elapsed = endTime - startTime;
    result.executionTimeUs = elapsed.count();

    //Calculate Metrics
    result.calculateMetrics();
    return result;
}

// Linear Search by Patient ID with Early Exit (Sorted)
inline SearchResultLL sortedLinearSearchByIDLL(const SinglyLinkedList& list, const string& targetID){
    SearchResultLL result;
    result.algorithmName = "Linked List Linear Search by Patient ID (Sorted)";

    //Start time
    auto startTime = chrono::high_resolution_clock::now();
    
    Node* current = list.getHead();
    while (current != nullptr){
        result.comparisons++;

        if(current -> data.patientID == targetID){
            result.matches.pushBack(current -> data);
            break;
        } else if (current -> data.patientID > targetID){ 
            // Sorted list is search in ascending order
            //impossible to have target ID ahead
            break;// early exit
        }
        current = current -> next;
    }

    //Stop timer
    auto endTime = chrono::high_resolution_clock::now();
    chrono::duration<double, micro> elapsed = endTime - startTime;
    result.executionTimeUs = elapsed.count();

    //Calculate Metrics
    result.calculateMetrics();
    return result;
}

// Linear Search by Total Cost Range (Unsorted)
inline SearchResultLL linearSearchByTotalCostRangeLL(const SinglyLinkedList& list, double minCost, double maxCost){
    SearchResultLL result;
    result.algorithmName = "Linked List Linear Search by Cost Range (Unsorted)";

    //Start timer
    auto startTime = chrono::high_resolution_clock::now();

    Node* current = list.getHead();
    while (current != nullptr){
        result.comparisons++;
        if(current -> data.totalCost >= minCost && current -> data.totalCost <= maxCost){
            result.matches.pushBack(current -> data);
        }
        current = current -> next;
    }

    //Stop timer
    auto endTime = chrono::high_resolution_clock::now();
    chrono::duration<double, micro> elapsed = endTime - startTime;
    result.executionTimeUs = elapsed.count();

    //Calculate Metrics
    result.calculateMetrics();
    return result;
}

// Linear Search by Total Cost Range with Early Exit (Sorted)
inline SearchResultLL sortedLinearSearchByTotalCostRangeLL(const SinglyLinkedList& list, double minCost, double maxCost){
    SearchResultLL result;
    result.algorithmName = "Linked List Linear Search by Cost Range (Sorted)";

    //Start timer
    auto startTime = chrono::high_resolution_clock::now();

    Node* current = list.getHead();
    while (current != nullptr){
        result.comparisons++;
        if(current -> data.totalCost >= minCost && current -> data.totalCost <= maxCost){
            result.matches.pushBack(current -> data);
        } else if (current -> data.totalCost > maxCost){
            break;
        }
        current = current -> next;
    }

    //Stop timer
    auto endTime = chrono::high_resolution_clock::now();
    chrono::duration<double, micro> elapsed = endTime - startTime;
    result.executionTimeUs = elapsed.count();

    //Calculate Metrics
    result.calculateMetrics();
    return result;
}

//Helper function to display LL search result 
inline void printSearchResultsLL(const SearchResultLL& result, const string& queryDescription, int displayLimit = 15){
    cout << "\n==================================================================================================\n";
    cout << "                                SEARCH RESULTS (LINKED LIST)                                      \n";
    cout << "==================================================================================================\n";
    cout << left << setw(22) << "Query:"               << queryDescription << "\n";
    cout << left << setw(22) << "Algorithm: "          << result.algorithmName << "\n";
    cout << left << setw(22) << "Comparisons: "        << result.comparisons << "\n";
    cout << left << setw(22) << "Execution Time: "     << fixed << setprecision(2) << result.executionTimeUs << " us\n";
    cout << left << setw(22) << "Memory Footprint: "   << result.memoryFootprintBytes << " Bytes\n";
    cout << left << setw(22) << "Pointer Overhead: "   << result.pointerOverheadBytes << " Bytes\n";
    cout << left << setw(22) << "Total Matches Found: " << result.matches.getSize() << "\n";
    cout << "--------------------------------------------------------------------------------------------------\n";

    if(result.matches.getSize() == 0){
        cout << "No records found. \n";
        cout << "==================================================================================================\n";
        return;
    }

    // Display Table Header
    cout << left << setw(12) << "Patient ID" << right << setw(6) << "Age"
         << left << setw(20) << " Care Type" << right << setw(10) << "Stay(hrs)"
         << setw(14) << "Rate(MYR)" << setw(10) << "Visits" << setw(16) << "Total Cost(MYR)" << "\n";
    cout << "--------------------------------------------------------------------------------------------------\n";

    // Display Patients
    int count = 0;
    Node* current = result.matches.getHead();
    while(current != nullptr && count < displayLimit){
        const Patient& p = current -> data;
        cout << left << setw(12) << p.patientID << right << setw(6) << p.age
             << " " << left << setw(18) << p.careType << right << setw(10) << p.lengthOfStay
             << fixed << setprecision(2) << setw(14) << p.baseCostPerHour
             << setw(10) << p.visitsPerYear << setw(16) << p.totalCost << "\n";
        current = current -> next;
        count++;
    }

    if (result.matches.getSize() > displayLimit) {
        cout << "... and " << (result.matches.getSize() - displayLimit) << " more records not shown.\n";
    }

    cout << "==================================================================================================\n";
}

#endif
