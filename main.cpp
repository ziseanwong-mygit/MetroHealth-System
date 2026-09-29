#include "Patient.hpp"
#include "DynamicArray.hpp"
#include "SinglyLinkedList.hpp"
#include "CSVParser.hpp"
#include "CSVParserLL.hpp"
#include "Demographics.hpp"
#include "DemographicsLL.hpp"
#include "BubbleSort.hpp"
#include "QuickSort.hpp"
#include "MergeSort.hpp"

#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

// --- Helper Functions for Array Display ---
void printPatientList(const DynamicArray& arr, const string& title, int limit = 15) {
    cout << "\n==========================================================================================\n";
    cout << "                     PATIENT LIST (First " << limit << " records): " << title << "\n";
    cout << "==========================================================================================\n";
    cout << left << setw(12) << "Patient ID" << right << setw(6) << "Age"
         << left << setw(20) << "  Care Type" << right << setw(10) << "Stay(hrs)"
         << setw(14) << "Rate(MYR)" << setw(10) << "Visits" << setw(16) << "Total Cost(MYR)" << "\n";
    cout << "------------------------------------------------------------------------------------------\n";

    int count = (arr.getSize() < limit) ? arr.getSize() : limit;
    for (int i = 0; i < count; i++) {
        const Patient& p = arr[i];
        cout << left << setw(12) << p.patientID << right << setw(6) << p.age
             << "  " << left << setw(18) << p.careType << right << setw(10) << p.lengthOfStay
             << fixed << setprecision(2) << setw(14) << p.baseCostPerHour
             << setw(10) << p.visitsPerYear << setw(16) << p.totalCost << "\n";
    }
    cout << "------------------------------------------------------------------------------------------\n";
    cout << "Total array records loaded: " << arr.getSize() << " (Capacity: " << arr.getCapacity() << ")\n";
}

// --- Helper Functions for Linked List Display ---
void printPatientListLL(const SinglyLinkedList& list, const string& title, int limit = 15) {
    cout << "\n==========================================================================================\n";
    cout << "                PATIENT LIST (LINKED LIST - First " << limit << " records): " << title << "\n";
    cout << "==========================================================================================\n";
    cout << left << setw(12) << "Patient ID" << right << setw(6) << "Age"
         << left << setw(20) << "  Care Type" << right << setw(10) << "Stay(hrs)"
         << setw(14) << "Rate(MYR)" << setw(10) << "Visits" << setw(16) << "Total Cost(MYR)" << "\n";
    cout << "------------------------------------------------------------------------------------------\n";

    int count = 0;
    Node* curr = list.getHead();
    while (curr != nullptr && count < limit) {
        const Patient& p = curr->data;
        cout << left << setw(12) << p.patientID << right << setw(6) << p.age
             << "  " << left << setw(18) << p.careType << right << setw(10) << p.lengthOfStay
             << fixed << setprecision(2) << setw(14) << p.baseCostPerHour
             << setw(10) << p.visitsPerYear << setw(16) << p.totalCost << "\n";
        curr = curr->next;
        count++;
    }
    cout << "------------------------------------------------------------------------------------------\n";
    cout << "Total linked list records loaded: " << list.getSize() << "\n";
}

int main() {
    // Initialize Arrays
    DynamicArray facA_Arr, facB_Arr, facC_Arr;
    cout << "Loading Array datasets...\n";
    loadCSV("dataset1 facility_a.csv", facA_Arr);
    loadCSV("dataset2 facility_b.csv", facB_Arr);
    loadCSV("dataset3_facility_c.csv", facC_Arr);

    // Initialize Linked Lists
    SinglyLinkedList facA_LL, facB_LL, facC_LL;
    cout << "Loading Linked List datasets...\n";
    loadCSV_LL("dataset1 facility_a.csv", facA_LL);
    loadCSV_LL("dataset2 facility_b.csv", facB_LL);
    loadCSV_LL("dataset3_facility_c.csv", facC_LL);

    int mainChoice = 0;

    while (mainChoice != 99) {
        cout << "\n========================================================\n";
        cout << "  HEALTHCARE DATA ANALYTICS SYSTEM (TESTING HARNESS)\n";
        cout << "========================================================\n";
        cout << " [1] Record Review\n";
        cout << " [2] Patient Demographic & Billing Categorization\n";
        cout << " [3] Healthcare Expenditure & Service Analysis\n";
        cout << " [4] Sorting\n";
        cout << " [5] Searching\n";
        cout << " [99] Exit\n";
        cout << "Enter your choice: ";
        
        if (!(cin >> mainChoice)) {
            cin.clear();
            string discard;
            getline(cin, discard);
            continue;
        }

        // Section A: Display & Analysis Tasks
        if (mainChoice >= 1 && mainChoice <= 3) {
            char structType;
            int datasetNum;
            
            cout << "Enter structure (a = Array, l = Linked List) and Dataset (1, 2, or 3) [e.g., a 1]: ";
            cin >> structType >> datasetNum;

            if ((structType != 'a' && structType != 'l') || (datasetNum < 1 || datasetNum > 3)) {
                cout << "Invalid input. Please use format like 'a 1' or 'l 2'.\n";
                continue;
            }

            cout << "\n[Executing Task " << mainChoice << "] using " 
                 << (structType == 'a' ? "Array" : "Linked List") << " on Dataset " << datasetNum << "...\n";

            // Logic for Task 1: Record Review
            if (mainChoice == 1) {
                if (structType == 'a') {
                    if (datasetNum == 1) printPatientList(facA_Arr, "Facility A");
                    else if (datasetNum == 2) printPatientList(facB_Arr, "Facility B");
                    else if (datasetNum == 3) printPatientList(facC_Arr, "Facility C");
                } else {
                    if (datasetNum == 1) printPatientListLL(facA_LL, "Facility A");
                    else if (datasetNum == 2) printPatientListLL(facB_LL, "Facility B");
                    else if (datasetNum == 3) printPatientListLL(facC_LL, "Facility C");
                }
            }
            // Logic for Task 2: Demographic Categorization
            else if (mainChoice == 2) {
                if (structType == 'a') {
                    if (datasetNum == 1) printDemographicReport(facA_Arr, "Facility A");
                    else if (datasetNum == 2) printDemographicReport(facB_Arr, "Facility B");
                    else if (datasetNum == 3) printDemographicReport(facC_Arr, "Facility C");
                } else {
                    if (datasetNum == 1) printDemographicReportLL(facA_LL, "Facility A");
                    else if (datasetNum == 2) printDemographicReportLL(facB_LL, "Facility B");
                    else if (datasetNum == 3) printDemographicReportLL(facC_LL, "Facility C");
                }
            }
            // Logic for Task 3: Healthcare Expenditure
            else if (mainChoice == 3) {
                if (structType == 'a') {
                    if (datasetNum == 1) printCareTypeSummary(facA_Arr, "Facility A");
                    else if (datasetNum == 2) printCareTypeSummary(facB_Arr, "Facility B");
                    else if (datasetNum == 3) printCareTypeSummary(facC_Arr, "Facility C");
                } else {
                    if (datasetNum == 1) printCareTypeSummaryLL(facA_LL, "Facility A");
                    else if (datasetNum == 2) printCareTypeSummaryLL(facB_LL, "Facility B");
                    else if (datasetNum == 3) printCareTypeSummaryLL(facC_LL, "Facility C");
                }
            }
        }
        
        // Section B: Sorting Task
        else if (mainChoice == 4) {
            cout << "\n========================================================\n";
            cout << "               DATASET SORTING MODULE                  \n";
            cout << "========================================================\n";

            // Step 1: User selects sorting algorithm
            cout << " Select a sorting algorithm:\n";
            cout << "  [1] Bubble Sort\n";
            cout << "  [2] Quick Sort\n";
            cout << "  [3] Merge Sort\n";
            cout << " Enter choice (1-3): ";
            int algoChoice = 0;
            cin >> algoChoice;
            if (algoChoice < 1 || algoChoice > 3) {
                cout << "Invalid algorithm selection.\n";
            } else {
                // Step 2: User selects a dataset
                cout << "\n Select a dataset to sort:\n";
                cout << "  [1] Facility A (General Hospital)\n";
                cout << "  [2] Facility B (University Medical Center)\n";
                cout << "  [3] Facility C (Community Health Clinic)\n";
                cout << "  [4] All 3 facilities\n";
                cout << " Enter choice (1-4): ";
                int datasetChoice = 0;
                cin >> datasetChoice;

                // Step 3: User selects attribute to sort by
                cout << "\n Select an attribute to sort by:\n";
                cout << "  [1] Age\n";
                cout << "  [2] Visit duration (length of stay)\n";
                cout << "  [3] Total medical cost\n";
                cout << " Enter choice (1-3): ";
                int attrChoice = 0;
                cin >> attrChoice;

                // Determine the sorting criterion based on user input
                SortCriterion criterion = SORT_BY_AGE;
                if (attrChoice == 2) criterion = SORT_BY_VISIT_DURATION;
                else if (attrChoice == 3) criterion = SORT_BY_TOTAL_COST;

                // Step 4: User selects sort order
                cout << "\n Select an ordering:\n";
                cout << "  [1] Ascending\n";
                cout << "  [2] Descending\n";
                cout << " Enter choice (1-2): ";
                int orderChoice = 0;
                cin >> orderChoice;
                SortOrder order = (orderChoice == 2) ? DESCENDING : ASCENDING;

                // Execute the chosen algorithm on the chosen dataset(s)
                if (algoChoice == 1) {
                    // Bubble Sort
                    if (datasetChoice == 1) {
                        runSortingExperiment(facA_Arr, facA_LL, "Facility A", criterion, order);
                    } else if (datasetChoice == 2) {
                        runSortingExperiment(facB_Arr, facB_LL, "Facility B", criterion, order);
                    } else if (datasetChoice == 3) {
                        runSortingExperiment(facC_Arr, facC_LL, "Facility C", criterion, order);
                    } else if (datasetChoice == 4) {
                        cout << "\n>>> SORTING FACILITY A <<<\n";
                        runSortingExperiment(facA_Arr, facA_LL, "Facility A", criterion, order);
                        cout << "\n>>> SORTING FACILITY B <<<\n";
                        runSortingExperiment(facB_Arr, facB_LL, "Facility B", criterion, order);
                        cout << "\n>>> SORTING FACILITY C <<<\n";
                        runSortingExperiment(facC_Arr, facC_LL, "Facility C", criterion, order);
                    } else {
                        cout << "Invalid dataset selection.\n";
                    }
                } else if (algoChoice == 2) {
                    // Quick Sort
                    if (datasetChoice == 1) {
                        runQuickSortExperiment(facA_Arr, facA_LL, "Facility A", criterion, order);
                    } else if (datasetChoice == 2) {
                        runQuickSortExperiment(facB_Arr, facB_LL, "Facility B", criterion, order);
                    } else if (datasetChoice == 3) {
                        runQuickSortExperiment(facC_Arr, facC_LL, "Facility C", criterion, order);
                    } else if (datasetChoice == 4) {
                        cout << "\n>>> SORTING FACILITY A <<<\n";
                        runQuickSortExperiment(facA_Arr, facA_LL, "Facility A", criterion, order);
                        cout << "\n>>> SORTING FACILITY B <<<\n";
                        runQuickSortExperiment(facB_Arr, facB_LL, "Facility B", criterion, order);
                        cout << "\n>>> SORTING FACILITY C <<<\n";
                        runQuickSortExperiment(facC_Arr, facC_LL, "Facility C", criterion, order);
                    } else {
                        cout << "Invalid dataset selection.\n";
                    }
                } else {
                    // Merge Sort
                    if (datasetChoice == 1) {
                        runMergeSortExperiment(facA_Arr, facA_LL, "Facility A", criterion, order);
                    } else if (datasetChoice == 2) {
                        runMergeSortExperiment(facB_Arr, facB_LL, "Facility B", criterion, order);
                    } else if (datasetChoice == 3) {
                        runMergeSortExperiment(facC_Arr, facC_LL, "Facility C", criterion, order);
                    } else if (datasetChoice == 4) {
                        cout << "\n>>> SORTING FACILITY A <<<\n";
                        runMergeSortExperiment(facA_Arr, facA_LL, "Facility A", criterion, order);
                        cout << "\n>>> SORTING FACILITY B <<<\n";
                        runMergeSortExperiment(facB_Arr, facB_LL, "Facility B", criterion, order);
                        cout << "\n>>> SORTING FACILITY C <<<\n";
                        runMergeSortExperiment(facC_Arr, facC_LL, "Facility C", criterion, order);
                    } else {
                        cout << "Invalid dataset selection.\n";
                    }
                }
            }
        }
        
        // Section C: Searching Task (For Member 3/4)
        else if (mainChoice == 5) {
            int searchMethod;
            cout << "Select Searching Method:\n";
            cout << " [1] Method 1\n";
            cout << " [2] Method 2\n";
            cout << "Choice: ";
            cin >> searchMethod;
            cout << "\n[Executing Searching Method " << searchMethod << "] (Placeholder)...\n";
        }
        
        else if (mainChoice == 99) {
            cout << "\nExiting System. Goodbye!\n";
        } 
        
        else {
            cout << "\nInvalid choice.\n";
        }
    }

    return 0;
}