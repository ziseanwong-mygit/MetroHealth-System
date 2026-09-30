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

#include "SearchingArray.hpp"
#include "SearchingLL.hpp"
#include "SearchUtils.hpp"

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
        
                // Section C: Searching Task (Array & Linked List)
        else if (mainChoice == 5) {
            char structType;
            int datasetNum;
            cout << "\nEnter structure (a = Array, l = Linked List, b = Both / Head-to-Head Benchmark)\n"
                 << "and Dataset (1, 2, or 3) [e.g., a 1 or b 2]: ";
            cin >> structType >> datasetNum;

            DynamicArray* targetArr = nullptr;
            SinglyLinkedList* targetLL = nullptr;
            string facName = "";

            if (datasetNum == 1) { targetArr = &facA_Arr; targetLL = &facA_LL; facName = "Facility A"; }
            else if (datasetNum == 2) { targetArr = &facB_Arr; targetLL = &facB_LL; facName = "Facility B"; }
            else if (datasetNum == 3) { targetArr = &facC_Arr; targetLL = &facC_LL; facName = "Facility C"; }
            else {
                cout << "Invalid dataset selection.\n";
                continue;
            }

            // ==========================================
            // MODE B: HEAD-TO-HEAD COMPARISON (Array vs LL)
            // ==========================================
            if (structType == 'b') {
                string pid;
                cout << "\n=======================================================\n";
                cout << "   COMPREHENSIVE BENCHMARK (ARRAY vs LINKED LIST): " << facName << "\n";
                cout << "=======================================================\n";
                cout << "Enter Patient ID to benchmark (e.g., PT1050): ";
                cin >> pid;

                // 1. Array Searches
                SearchResultArray arrLin = linearSearchByID(*targetArr, pid);
                SearchResultArray arrBin = binarySearchByID(*targetArr, pid);

                // 2. Linked List Searches
                SearchResultLL llLin = linearSearchByIDLL(*targetLL, pid);
                SearchResultLL llSort = sortedLinearSearchByIDLL(*targetLL, pid);

                printHeadToHeadBenchmark(arrLin, arrBin, llLin, llSort);
            }

            // ==========================================
            // MODE A: ARRAY SEARCH SUBMENU
            // ==========================================
            else if (structType == 'a') {
                cout << "\n=======================================================\n";
                cout << "       SEARCHING EXPERIMENTS (ARRAY): " << facName << "\n";
                cout << "=======================================================\n";
                cout << " [1] Search by Patient ID (Unsorted Linear vs. Sorted Binary)\n";
                cout << " [2] Search by Care Type (Linear Search)\n";
                cout << " [3] Search by Age Group (Unsorted Linear vs. Sorted Jump Search)\n";
                cout << " [4] Search by Visit Duration Threshold (Unsorted Linear vs. Sorted Jump Search)\n";
                cout << " [5] Search by Total Cost Range (Unsorted Linear vs. Sorted Jump Search)\n";
                cout << "Enter search option (1-5): ";
                int opt;
                cin >> opt;

                if (opt == 1) {
                    string pid;
                    cout << "Enter Patient ID (e.g., PT1010): ";
                    cin >> pid;

                    SearchResultArray unsortedRes = linearSearchByID(*targetArr, pid);
                    SearchResultArray sortedRes = binarySearchByID(*targetArr, pid);

                    printSearchResults(sortedRes, "Patient ID == " + pid);
                    printSearchComparison(unsortedRes, sortedRes);

                } else if (opt == 2) {
                    cout << "Select Care Type: [1] Emergency [2] Inpatient [3] Outpatient [4] Vaccination [5] Rehabilitation [6] Routine Checkup: ";
                    int ctChoice;
                    cin >> ctChoice;
                    string ct;
                    if (ctChoice == 1) ct = "Emergency";
                    else if (ctChoice == 2) ct = "Inpatient";
                    else if (ctChoice == 3) ct = "Outpatient";
                    else if (ctChoice == 4) ct = "Vaccination";
                    else if (ctChoice == 5) ct = "Rehabilitation";
                    else if (ctChoice == 6) ct = "Routine Checkup";
                    else {
                        cout << "Invalid Care Type selection.\n";
                    }

                    if (!ct.empty()) {
                        SearchResultArray res = linearSearchByCareType(*targetArr, ct);
                        printSearchResults(res, "Care Type == " + ct);
                        printSearchPerformanceSingle(res);
                    }

                } else if (opt == 3) {
                    int g;
                    cout << "Select Age Group (0=Pediatrics, 1=Young Adult, 2=Early Career, 3=Late Career, 4=Senior): ";
                    cin >> g;
                    if (g >= 0 && g < AGE_GROUP_COUNT) {
                        AgeGroup targetGroup = (AgeGroup)g;

                        // 1. Unsorted search
                        SearchResultArray unsortedRes = linearSearchByAgeGroup(*targetArr, targetGroup);
                        printSearchResults(unsortedRes, "Age Group == " + ageGroupLabel(targetGroup));

                        // 2. Sort copy by Age ascending
                        DynamicArray sortedArr = *targetArr;
                        SortPerformanceMetrics metrics;
                        quickSortArray(sortedArr, SORT_BY_AGE, ASCENDING, facName, metrics);

                        // 3. Sorted Jump Search
                        SearchResultArray sortedRes = jumpSearchByAgeGroup(sortedArr, targetGroup);

                        // 4. Comparison Table
                        printSearchComparison(unsortedRes, sortedRes);
                    } else {
                        cout << "Invalid Age Group selection.\n";
                    }

                } else if (opt == 4) {
                    int minHrs;
                    cout << "Enter Minimum Stay Duration in Hours (e.g., 24): ";
                    cin >> minHrs;

                    // 1. Unsorted search
                    SearchResultArray unsortedRes = linearSearchByStayThreshold(*targetArr, minHrs);
                    printSearchResults(unsortedRes, "Stay Duration > " + to_string(minHrs) + " hours");

                    // 2. Sort copy by Visit Duration ascending
                    DynamicArray sortedArr = *targetArr;
                    SortPerformanceMetrics metrics;
                    quickSortArray(sortedArr, SORT_BY_VISIT_DURATION, ASCENDING, facName, metrics);

                    // 3. Sorted Jump Search
                    SearchResultArray sortedRes = jumpSearchByStayThreshold(sortedArr, minHrs);

                    // 4. Comparison Table
                    printSearchComparison(unsortedRes, sortedRes);

                } else if (opt == 5) {
                    double minCost, maxCost;
                    cout << "Enter Minimum Total Cost (MYR): ";
                    cin >> minCost;
                    cout << "Enter Maximum Total Cost (MYR): ";
                    cin >> maxCost;

                    // 1. Unsorted search
                    SearchResultArray unsortedRes = linearSearchByTotalCostRange(*targetArr, minCost, maxCost);
                    printSearchResults(unsortedRes, "Total Cost between MYR " + to_string((int)minCost) + " and MYR " + to_string((int)maxCost));

                    // 2. Sort copy by Total Cost ascending
                    DynamicArray sortedArr = *targetArr;
                    SortPerformanceMetrics metrics;
                    quickSortArray(sortedArr, SORT_BY_TOTAL_COST, ASCENDING, facName, metrics);

                    // 3. Sorted Jump Search
                    SearchResultArray sortedRes = jumpSearchByTotalCostRange(sortedArr, minCost, maxCost);

                    // 4. Comparison Table
                    printSearchComparison(unsortedRes, sortedRes);

                } else {
                    cout << "Invalid search option.\n";
                }
            }

            // ==========================================
            // MODE L: LINKED LIST SEARCH SUBMENU
            // ==========================================
            else if (structType == 'l') {
                cout << "\n=======================================================\n";
                cout << "    SEARCHING EXPERIMENTS (LINKED LIST): " << facName << "\n";
                cout << "=======================================================\n";
                cout << " [1] Search by Patient ID (Unsorted Linear vs. Sorted Early-Exit)\n";
                cout << " [2] Search by Care Type (Linear Search)\n";
                cout << " [3] Search by Age Group (Unsorted Linear vs. Sorted Early-Exit)\n";
                cout << " [4] Search by Visit Duration Threshold (Unsorted Linear vs. Sorted Early-Exit)\n";
                cout << " [5] Search by Total Cost Range (Unsorted Linear vs. Sorted Early-Exit)\n";
                cout << "Enter search option (1-5): ";
                int opt;
                cin >> opt;

                if (opt == 1) {
                    string pid;
                    cout << "Enter Patient ID (e.g., PT1010): ";
                    cin >> pid;

                    SearchResultLL unsortedRes = linearSearchByIDLL(*targetLL, pid);
                    SearchResultLL sortedRes = sortedLinearSearchByIDLL(*targetLL, pid);

                    printSearchResultsLL(sortedRes, "Patient ID == " + pid);
                    printSearchComparisonLL(unsortedRes, sortedRes);

                } else if (opt == 2) {
                    cout << "Select Care Type: [1] Emergency [2] Inpatient [3] Outpatient [4] Vaccination [5] Rehabilitation [6] Routine Checkup: ";
                    int ctChoice;
                    cin >> ctChoice;
                    string ct;
                    if (ctChoice == 1) ct = "Emergency";
                    else if (ctChoice == 2) ct = "Inpatient";
                    else if (ctChoice == 3) ct = "Outpatient";
                    else if (ctChoice == 4) ct = "Vaccination";
                    else if (ctChoice == 5) ct = "Rehabilitation";
                    else if (ctChoice == 6) ct = "Routine Checkup";
                    else {
                        cout << "Invalid Care Type selection.\n";
                    }

                    if (!ct.empty()) {
                        SearchResultLL res = linearSearchByCareTypeLL(*targetLL, ct);
                        printSearchResultsLL(res, "Care Type == " + ct);
                        printSearchPerformanceSingleLL(res);
                    }

                } else if (opt == 3) {
                    int g;
                    cout << "Select Age Group (0=Pediatrics, 1=Young Adult, 2=Early Career, 3=Late Career, 4=Senior): ";
                    cin >> g;
                    if (g >= 0 && g < AGE_GROUP_COUNT) {
                        AgeGroup targetGroup = (AgeGroup)g;

                        // 1. Unsorted search
                        SearchResultLL unsortedRes = linearSearchByAgeGroupLL(*targetLL, targetGroup);
                        printSearchResultsLL(unsortedRes, "Age Group == " + ageGroupLabel(targetGroup));

                        // 2. Sort copy by Age ascending
                        SinglyLinkedList sortedLL = *targetLL;
                        SortPerformanceMetrics metrics;
                        mergeSortLinkedList(sortedLL, SORT_BY_AGE, ASCENDING, facName, metrics);

                        // 3. Sorted Early-Exit Search
                        SearchResultLL sortedRes = sortedLinearSearchByAgeGroupLL(sortedLL, targetGroup);

                        // 4. Comparison Table
                        printSearchComparisonLL(unsortedRes, sortedRes);
                    } else {
                        cout << "Invalid Age Group selection.\n";
                    }

                } else if (opt == 4) {
                    int minHrs;
                    cout << "Enter Minimum Stay Duration in Hours (e.g., 24): ";
                    cin >> minHrs;

                    // 1. Unsorted search
                    SearchResultLL unsortedRes = linearSearchByStayThresholdLL(*targetLL, minHrs);
                    printSearchResultsLL(unsortedRes, "Stay Duration > " + to_string(minHrs) + " hours");

                    // 2. Sort copy by Visit Duration ascending
                    SinglyLinkedList sortedLL = *targetLL;
                    SortPerformanceMetrics metrics;
                    mergeSortLinkedList(sortedLL, SORT_BY_VISIT_DURATION, ASCENDING, facName, metrics);

                    // 3. Sorted Search
                    SearchResultLL sortedRes = sortedLinearSearchByStayThresholdLL(sortedLL, minHrs);

                    // 4. Comparison Table
                    printSearchComparisonLL(unsortedRes, sortedRes);

                } else if (opt == 5) {
                    double minCost, maxCost;
                    cout << "Enter Minimum Total Cost (MYR): ";
                    cin >> minCost;
                    cout << "Enter Maximum Total Cost (MYR): ";
                    cin >> maxCost;

                    // 1. Unsorted search
                    SearchResultLL unsortedRes = linearSearchByTotalCostRangeLL(*targetLL, minCost, maxCost);
                    printSearchResultsLL(unsortedRes, "Total Cost between MYR " + to_string((int)minCost) + " and MYR " + to_string((int)maxCost));

                    // 2. Sort copy by Total Cost ascending
                    SinglyLinkedList sortedLL = *targetLL;
                    SortPerformanceMetrics metrics;
                    mergeSortLinkedList(sortedLL, SORT_BY_TOTAL_COST, ASCENDING, facName, metrics);

                    // 3. Sorted Early-Exit Search
                    SearchResultLL sortedRes = sortedLinearSearchByTotalCostRangeLL(sortedLL, minCost, maxCost);

                    // 4. Comparison Table
                    printSearchComparisonLL(unsortedRes, sortedRes);

                } else {
                    cout << "Invalid search option.\n";
                }
            }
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