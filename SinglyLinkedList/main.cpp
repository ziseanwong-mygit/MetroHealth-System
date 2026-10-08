#include "Patient.hpp"
#include "SinglyLinkedList.hpp"
#include "CSVParser.hpp"
#include "Demographics.hpp"
#include "SortUtils.hpp"
#include "BubbleSort.hpp"
#include "QuickSort.hpp"
#include "MergeSort.hpp"
#include "AllFacilitiesSort.hpp"
#include "Searching.hpp"
#include "SearchUtils.hpp"

#include <cctype>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>

using namespace std;

int getValidatedInteger(const string& prompt) {
    int value;

    while (true) {
        cout << prompt;

        if (cin >> value) {
            return value;
        }

        cout << "Invalid input. Please enter a number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

int getMenuChoice(
    const string& prompt,
    int minimum,
    int maximum,
    bool allowBack = true
) {
    while (true) {
        int choice = getValidatedInteger(prompt);

        if (allowBack && choice == 0) {
            return 0;
        }

        if (choice >= minimum && choice <= maximum) {
            return choice;
        }

        if (allowBack) {
            cout << "Invalid selection. Please enter 0 or a value from "
                 << minimum << " to " << maximum << ".\n";
        } else {
            cout << "Invalid selection. Please enter a value from "
                 << minimum << " to " << maximum << ".\n";
        }
    }
}

// Display Patient Records
// Display Patient Records with Pagination
void printPatientList(
    const SinglyLinkedList& list,
    const string& title,
    int pageSize = 15
) {
    if (list.getSize() == 0) {
        cout << "\nNo patient records found.\n";
        return;
    }

    int totalRecords = list.getSize();
    int totalPages =
        (totalRecords + pageSize - 1) / pageSize;

    int currentPage = 1;

    while (true) {
        int startIndex =
            (currentPage - 1) * pageSize;

        int endIndex =
            startIndex + pageSize;

        if (endIndex > totalRecords) {
            endIndex = totalRecords;
        }

        Node* current = list.getHead();

        for (int i = 0;
             i < startIndex && current != nullptr;
             i++) {
            current = current->next;
        }

        cout << "\n==================================================================================================\n";
        cout << "                     PATIENT RECORDS: " << title << "\n";
        cout << "==================================================================================================\n";
        cout << "Page " << currentPage
             << " of " << totalPages
             << " | Showing records "
             << startIndex + 1
             << " - " << endIndex
             << " of " << totalRecords
             << "\n";
        cout << "--------------------------------------------------------------------------------------------------\n";

        cout << left
             << setw(12) << "Patient ID"
             << right
             << setw(6) << "Age"
             << left
             << setw(22) << "  Care Type"
             << right
             << setw(12) << "Stay (hrs)"
             << setw(14) << "Rate (MYR)"
             << setw(10) << "Visits"
             << setw(18) << "Total Cost (MYR)"
             << "\n";

        cout << "--------------------------------------------------------------------------------------------------\n";

        int displayed = 0;

        while (current != nullptr &&
               displayed < pageSize) {

            const Patient& patient =
                current->data;

            cout << left
                 << setw(12) << patient.patientID
                 << right
                 << setw(6) << patient.age
                 << "  "
                 << left
                 << setw(20) << patient.careType
                 << right
                 << setw(12) << patient.lengthOfStay
                 << fixed << setprecision(2)
                 << setw(14) << patient.baseCostPerHour
                 << setw(10) << patient.visitsPerYear
                 << setw(18) << patient.totalCost
                 << "\n";

            current = current->next;
            displayed++;
        }

        cout << "--------------------------------------------------------------------------------------------------\n";
        cout << " [1] Next Page\n";
        cout << " [2] Previous Page\n";
        cout << " [0] Back to Dataset Selection\n";
        cout << "==================================================================================================\n";

        int pageChoice =
            getValidatedInteger("Enter your choice: ");

        if (pageChoice == 0) {
            return;
        }

        if (pageChoice == 1) {
            if (currentPage < totalPages) {
                currentPage++;
            }
            else {
                cout << "\nYou are already on the last page.\n";
            }
        }

        else if (pageChoice == 2) {
            if (currentPage > 1) {
                currentPage--;
            }
            else {
                cout << "\nYou are already on the first page.\n";
            }
        }

        else {
            cout << "\nInvalid selection. Please select 0, 1, or 2.\n";
        }
    }
}


// Select Dataset
const SinglyLinkedList* selectDataset(
    int datasetChoice,
    const SinglyLinkedList& facilityA,
    const SinglyLinkedList& facilityB,
    const SinglyLinkedList& facilityC
) {
    if (datasetChoice == 1) {
        return &facilityA;
    }
    else if (datasetChoice == 2) {
        return &facilityB;
    }
    else if (datasetChoice == 3) {
        return &facilityC;
    }
    return nullptr;
}


// Display Dataset Selection
string getDatasetName(int datasetChoice) {
    if (datasetChoice == 1) {
        return "Facility A - General Hospital";
    }
    else if (datasetChoice == 2) {
        return "Facility B - University Medical Center";
    }
    else if (datasetChoice == 3) {
        return "Facility C - Community Clinic";
    }
    return "Unknown Dataset";
}


// Ask User to Select Dataset
int askDatasetChoice() {
    while (true) {
        cout << "\n============================================================\n";
        cout << "                    SELECT DATASET\n";
        cout << "============================================================\n";
        cout << " [1] Facility A - General Hospital\n";
        cout << " [2] Facility B - University Medical Center\n";
        cout << " [3] Facility C - Community Clinic\n";
        cout << " [0] Back\n";
        cout << "============================================================\n";

        int datasetChoice =
            getValidatedInteger("Enter your choice: ");

        if (datasetChoice >= 0 && datasetChoice <= 3) {
            return datasetChoice;
        }

        cout << "\nInvalid selection. Please select 0, 1, 2, or 3.";
    }
}

inline void printCareTypeSummaryAll(
    const SinglyLinkedList& facilityA,
    const SinglyLinkedList& facilityB,
    const SinglyLinkedList& facilityC
) {
    string names[MAX_CARE_TYPES];
    int counts[MAX_CARE_TYPES] = {0};
    double costs[MAX_CARE_TYPES] = {0.0};
    double visitDurations[MAX_CARE_TYPES] = {0.0};
    int distinctTypes = 0;

    const SinglyLinkedList* facilities[3] = {
        &facilityA,
        &facilityB,
        &facilityC
    };

    for (int f = 0; f < 3; f++) {
        for (Node* current = facilities[f]->getHead();
             current != nullptr;
             current = current->next) {

            const Patient& patient = current->data;

            int foundIndex = -1;

            for (int i = 0; i < distinctTypes; i++) {
                if (names[i] == patient.careType) {
                    foundIndex = i;
                    break;
                }
            }

            if (foundIndex != -1) {
                counts[foundIndex]++;
                costs[foundIndex] += patient.totalCost;
                visitDurations[foundIndex] += patient.lengthOfStay;
            }
            else if (distinctTypes < MAX_CARE_TYPES) {
                names[distinctTypes] = patient.careType;
                counts[distinctTypes] = 1;
                costs[distinctTypes] = patient.totalCost;
                visitDurations[distinctTypes] = patient.lengthOfStay;
                distinctTypes++;
            }
        }
    }

    cout << "\n====================================================================================================\n";
    cout << "                     CARE TYPE EXPENDITURE SUMMARY: ALL FACILITIES\n";
    cout << "====================================================================================================\n";

    cout << left
         << setw(24) << "Care Type"
         << right
         << setw(12) << "Patients"
         << setw(20) << "Total Cost (MYR)"
         << setw(18) << "Avg Cost (MYR)"
         << setw(18) << "Avg Stay (hrs)"
         << "\n";

    cout << "----------------------------------------------------------------------------------------------------\n";

    for (int i = 0; i < distinctTypes; i++) {
        double averageCost =
            counts[i] > 0
                ? costs[i] / counts[i]
                : 0.0;

        double averageStay =
            counts[i] > 0
                ? visitDurations[i] / counts[i]
                : 0.0;

        cout << left
             << setw(24) << names[i]
             << right
             << setw(12) << counts[i]
             << fixed << setprecision(2)
             << setw(20) << costs[i]
             << setw(18) << averageCost
             << setw(18) << averageStay
             << "\n";
    }

    cout << "====================================================================================================\n";
}

int main() {
    // Singly linked lists creation:
    SinglyLinkedList facilityA;
    SinglyLinkedList facilityB;
    SinglyLinkedList facilityC;

    LoadPerformance loadPerformanceA;
    LoadPerformance loadPerformanceB;
    LoadPerformance loadPerformanceC;

    cout << "------------------------------------------------------------\n";
    cout << "SINGLY LINKED LIST IMPLEMENTATION - DATA LOADING...\n";

    bool loadedA = loadCSV(
        "dataset1 facility_a.csv",
        facilityA,
        loadPerformanceA
    );

    bool loadedB = loadCSV(
        "dataset2 facility_b.csv",
        facilityB,
        loadPerformanceB
    );

    bool loadedC = loadCSV(
        "dataset3_facility_c.csv",
        facilityC,
        loadPerformanceC
    );

    // Check Dataset Loading
    if (!loadedA || !loadedB || !loadedC) {
        cout << "Please make sure these files are in the same folder:\n";
        cout << " - dataset1 facility_a.csv\n";
        cout << " - dataset2 facility_b.csv\n";
        cout << " - dataset3_facility_c.csv\n";
        cout << "\nERROR: One or more datasets could not be loaded.\n";
        return 1;
    }

    cout << "Facility A records: " << facilityA.getSize() << "\n";
    cout << "Facility B records: " << facilityB.getSize() << "\n";
    cout << "Facility C records: " << facilityC.getSize() << "\n";
    cout << "\nAll datasets loaded successfully.\n";
    cout << "------------------------------------------------------------\n";

    printLoadPerformanceComparison(
        loadPerformanceA,
        loadPerformanceB,
        loadPerformanceC
    );

    // Main Menu
    int mainChoice = 0;

    while (mainChoice != 99) {

        cout << "\n============================================================\n";
        cout << "      HEALTHCARE ANALYSIS SYSTEM - SINGLY LINKED LIST \n";
        cout << "============================================================\n";
        cout << " [1] Record Review\n";
        cout << " [2] Patient Demographic & Billing Categorization\n";
        cout << " [3] Healthcare Expenditure & Service Analysis\n";
        cout << " [4] Sorting Experiments\n";
        cout << " [5] Searching Experiments\n";
        cout << " [99] Exit Program\n";
        cout << "============================================================\n";

        mainChoice = getValidatedInteger("Enter your choice: ");

        if (mainChoice == 1) {
            while (true) {
                int datasetChoice = askDatasetChoice();

                if (datasetChoice == 0) {
                    break;
                }

                const SinglyLinkedList* selectedList =
                    selectDataset(
                        datasetChoice,
                        facilityA,
                        facilityB,
                        facilityC
                    );

                printPatientList(
                    *selectedList,
                    getDatasetName(datasetChoice)
                );
            }
        }


        // ====================================================
        // OPTION 2: Demographic & Billing Categorization
        // ====================================================

        else if (mainChoice == 2) {

            while (true) {

                cout << "\n============================================================\n";
                cout << "                    SELECT DATASET\n";
                cout << "============================================================\n";
                cout << " [1] Facility A - General Hospital\n";
                cout << " [2] Facility B - University Medical Center\n";
                cout << " [3] Facility C - Community Clinic\n";
                cout << " [4] All Facilities\n";
                cout << " [0] Back to Main Menu\n";
                cout << "============================================================\n";

                int datasetChoice =
                    getMenuChoice(
                        "Enter your choice: ",
                        1,
                        4
                    );

                if (datasetChoice == 0) {
                    break;
                }

                // ------------------------------------------------
                // Facility A
                // ------------------------------------------------

                if (datasetChoice == 1) {

                    printDemographicReport(
                        facilityA,
                        "Facility A - General Hospital"
                    );
                }

                // ------------------------------------------------
                // Facility B
                // ------------------------------------------------

                else if (datasetChoice == 2) {

                    printDemographicReport(
                        facilityB,
                        "Facility B - University Medical Center"
                    );
                }

                // ------------------------------------------------
                // Facility C
                // ------------------------------------------------

                else if (datasetChoice == 3) {

                    printDemographicReport(
                        facilityC,
                        "Facility C - Community Clinic"
                    );
                }

                // ------------------------------------------------
                // All Facilities
                // ------------------------------------------------

                else if (datasetChoice == 4) {

                    printDemographicReportAll(
                        facilityA,
                        facilityB,
                        facilityC
                    );
                }
            }
        }
        // ====================================================
        // OPTION 3: Healthcare Expenditure & Service Analysis
        // ====================================================
        else if (mainChoice == 3) {
            while (true) {

            cout << "\n================================================================\n";
            cout << "      HEALTHCARE EXPENDITURE & SERVICE ANALYSIS\n";
            cout << "================================================================\n";
            cout << " [1] Total Medical Billing - Grouped by Dataset\n";
            cout << " [2] Total Medical Cost    - Group by Care Type\n";
            cout << " [3] Expenditure & Visit Duration Comparison\n";
            cout << " [4] Expenditure Comparison    - Grouped by Age Group & Dataset\n";
            cout << " [5] Visit Duration Comparison - Grouped by Age Group & Dataset\n";
            cout << " [0] Back to Main Menu\n";
            cout << "================================================================\n";

            int analysisChoice = getValidatedInteger("Enter your choice: ");

            if (analysisChoice == 0) {
                break;
            }

            if (analysisChoice == 1) {
                printTotalBillingComparison(
                    facilityA,
                    facilityB,
                    facilityC
                );
            }

            else if (analysisChoice == 2) {
                while (true) {
                    cout << "\n============================================================\n";
                    cout << "                    SELECT DATASET\n";
                    cout << "============================================================\n";
                    cout << " [1] Facility A - General Hospital\n";
                    cout << " [2] Facility B - University Medical Center\n";
                    cout << " [3] Facility C - Community Clinic\n";
                    cout << " [4] All Facilities\n";
                    cout << " [0] Back\n";
                    cout << "============================================================\n";

                    int datasetChoice =
                        getMenuChoice("Enter your choice: ", 1, 4);

                    if (datasetChoice == 0) {
                        break;
                    }

                    if (datasetChoice == 1) {
                        printCareTypeSummary(
                            facilityA,
                            "Facility A - General Hospital"
                        );
                    }

                    else if (datasetChoice == 2) {
                        printCareTypeSummary(
                            facilityB,
                            "Facility B - University Medical Center"
                        );
                    }

                    else if (datasetChoice == 3) {
                        printCareTypeSummary(
                            facilityC,
                            "Facility C - Community Clinic"
                        );
                    }

                    else if (datasetChoice == 4) {
                        printCareTypeSummaryAll(
                            facilityA,
                            facilityB,
                            facilityC
                        );
                    }
                }
            }

            else if (analysisChoice == 3) {
                printDatasetComparison(
                    facilityA,
                    facilityB,
                    facilityC
                );
            }

            else if (analysisChoice == 4) {
                printAgeGroupExpenditureComparison(
                    facilityA,
                    facilityB,
                    facilityC
                );
            }

            else if (analysisChoice == 5) {
                printAgeGroupVisitDurationComparison(
                    facilityA,
                    facilityB,
                    facilityC
                );
            }

            else {
                cout << "\nInvalid analysis option.";
            }
        }
    }

        // ====================================================
        // OPTION 4: Sorting Experiments
        // ====================================================
        else if (mainChoice == 4) {
            while (true) {
                cout << "\n============================================================\n";
                cout << "               DATASET SORTING EXPERIMENTS\n";
                cout << "============================================================\n";
                cout << " [1] Bubble Sort\n";
                cout << " [2] Quick Sort\n";
                cout << " [3] Merge Sort\n";
                cout << " [4] All 3 Algorithms (Comparison)\n";
                cout << " [0] Back to Main Menu\n";
                cout << "============================================================\n";
                cout << " Enter choice (0-4): ";
                int algoChoice = 0;
                cin >> algoChoice;
                if (algoChoice == 0) {
                    break;
                }
                else if (algoChoice < 0 || algoChoice > 4) {
                    cout << "Invalid algorithm selection.\n";
                    continue;
                }

                cout << "\n============================================================\n";
                cout << "                    SELECT DATASET\n";
                cout << "============================================================\n";
                cout << " [1] Facility A - General Hospital\n";
                cout << " [2] Facility B - University Medical Center\n";
                cout << " [3] Facility C - Community Clinic\n";
                cout << " [4] All 3 Facilities\n";
                cout << " [0] Back to Main Menu\n";
                cout << "============================================================\n";
                cout << " Enter choice (0-4): ";
                int datasetChoice = 0;
                cin >> datasetChoice;
                if (datasetChoice == 0) {
                    break;
                }
                else if (datasetChoice < 1 || datasetChoice > 4) {
                    cout << "Invalid dataset selection.\n";
                    continue;
                }

                cout << "\n============================================================\n";
                cout << "                  SELECT SORT ATTRIBUTE\n";
                cout << "============================================================\n";
                cout << " [1] Age\n";
                cout << " [2] Visit Duration (Length of Stay)\n";
                cout << " [3] Total Medical Cost\n";
                cout << " [0] Back to Main Menu\n";
                cout << "============================================================\n";
                cout << " Enter choice (0-3): ";
                int attrChoice = 0;
                cin >> attrChoice;
                if (attrChoice == 0) {
                    break;
                }
                else if (attrChoice < 1 || attrChoice > 3) {
                    cout << "Invalid attribute selection.\n";
                    continue;
                }

                SortCriterion criterion = SORT_BY_AGE;

                if (attrChoice == 2) {
                    criterion = SORT_BY_VISIT_DURATION;
                }
                else if (attrChoice == 3) {
                    criterion = SORT_BY_TOTAL_COST;
                }

                cout << "\n============================================================\n";
                cout << "                    SELECT SORT ORDER\n";
                cout << "============================================================\n";
                cout << " [1] Ascending\n";
                cout << " [2] Descending\n";
                cout << " [0] Back to Main Menu\n";
                cout << "============================================================\n";
                cout << " Enter choice (0-2): ";
                int orderChoice = 0;
                cin >> orderChoice;
                if (orderChoice == 0) {
                    break;
                }
                else if (orderChoice < 1 || orderChoice > 2) {
                    cout << "Invalid order selection.\n";
                    continue;
                }

                SortOrder order =
                    (orderChoice == 2)
                        ? DESCENDING
                        : ASCENDING;

                if (algoChoice == 1) {
                    if (datasetChoice == 1) {
                        runBubbleSortExperiment(
                            facilityA,
                            "Facility A",
                            criterion,
                            order
                        );
                    }
                    else if (datasetChoice == 2) {
                        runBubbleSortExperiment(
                            facilityB,
                            "Facility B",
                            criterion,
                            order
                        );
                    }
                    else if (datasetChoice == 3) {
                        runBubbleSortExperiment(
                            facilityC,
                            "Facility C",
                            criterion,
                            order
                        );
                    }
                    else {
                        runBubbleSortAllFacilities(
                            facilityA,
                            facilityB,
                            facilityC,
                            criterion,
                            order
                        );
                    }
                }
                else if (algoChoice == 2) {
                    if (datasetChoice == 1) {
                        runQuickSortExperiment(
                            facilityA,
                            "Facility A",
                            criterion,
                            order
                        );
                    }
                    else if (datasetChoice == 2) {
                        runQuickSortExperiment(
                            facilityB,
                            "Facility B",
                            criterion,
                            order
                        );
                    }
                    else if (datasetChoice == 3) {
                        runQuickSortExperiment(
                            facilityC,
                            "Facility C",
                            criterion,
                            order
                        );
                    }
                    else {
                        runQuickSortAllFacilities(
                            facilityA,
                            facilityB,
                            facilityC,
                            criterion,
                            order
                        );
                    }
                }
                else if (algoChoice == 3) {
                    if (datasetChoice == 1) {
                        runMergeSortExperiment(
                            facilityA,
                            "Facility A",
                            criterion,
                            order
                        );
                    }
                    else if (datasetChoice == 2) {
                        runMergeSortExperiment(
                            facilityB,
                            "Facility B",
                            criterion,
                            order
                        );
                    }
                    else if (datasetChoice == 3) {
                        runMergeSortExperiment(
                            facilityC,
                            "Facility C",
                            criterion,
                            order
                        );
                    }
                    else {
                        runMergeSortAllFacilities(
                            facilityA,
                            facilityB,
                            facilityC,
                            criterion,
                            order
                        );
                    }
                }
                else if (algoChoice == 4) {
                    if (datasetChoice == 1) {
                        runAllAlgorithmsExperiment(
                            facilityA,
                            "Facility A",
                            criterion,
                            order
                        );
                    }
                    else if (datasetChoice == 2) {
                        runAllAlgorithmsExperiment(
                            facilityB,
                            "Facility B",
                            criterion,
                            order
                        );
                    }
                    else if (datasetChoice == 3) {
                        runAllAlgorithmsExperiment(
                            facilityC,
                            "Facility C",
                            criterion,
                            order
                        );
                    }
                    else {
                        runAllAlgorithmsAllFacilities(
                            facilityA,
                            facilityB,
                            facilityC,
                            criterion,
                            order
                        );
                    }
                }

                cout << "\nSorting experiment completed.\n";
                break;
            }
        }

        // ====================================================
        // OPTION 5: Searching Experiments
        // ====================================================
        else if (mainChoice == 5) {
            while (true) {
                cout << "\n============================================================\n";
                cout << "                 DATASET SEARCHING EXPERIMENTS\n";
                cout << " [1] Facility A - General Hospital\n";
                cout << " [2] Facility B - University Medical Center\n";
                cout << " [3] Facility C - Community Clinic\n";
                cout << " [4] All 3 Facilities Combined\n";
                cout << " [0] Back\n";
                cout << "============================================================\n";

                int datasetChoice =
                    getMenuChoice("Enter your choice: ", 1, 4);

                if (datasetChoice == 0) {
                    break;
                }

                SinglyLinkedList allFacilitiesLL;
                const SinglyLinkedList* selectedLL = nullptr;
                string facName = "";

                if (datasetChoice >= 1 && datasetChoice <= 3) {
                    selectedLL =
                        selectDataset(
                            datasetChoice,
                            facilityA,
                            facilityB,
                            facilityC
                        );
                    facName =
                        getDatasetName(datasetChoice);
                } else if (datasetChoice == 4) {
                    allFacilitiesLL =
                        combineAllFacilities(
                            facilityA,
                            facilityB,
                            facilityC
                        );
                    selectedLL = &allFacilitiesLL;
                    facName = "All 3 Facilities Combined";
                }

                while (true) {
                    cout << "\n============================================================\n";
                    cout << "                  SELECT SEARCH CRITERION\n";
                    cout << "============================================================\n";
                    cout << " [1] Patient ID\n";
                    cout << " [2] Care Type\n";
                    cout << " [3] Age Group\n";
                    cout << " [4] Visit Duration Threshold\n";
                    cout << " [5] Total Cost Range\n";
                    cout << " [0] Select Another Dataset / Back\n";
                    cout << "============================================================\n";

                    int searchOption =
                        getMenuChoice("Enter your choice: ", 1, 5);

                    if (searchOption == 0) {
                        break;
                    }

                    if (searchOption == 1) {
                        cout << "\n------------------------------------------------------------\n";
                        cout << "                SEARCH BY PATIENT ID\n";
                        cout << "------------------------------------------------------------\n";
                        cout << "Enter Patient ID (e.g., PT1010): ";
                        string pid;
                        cin >> pid;

                        for (char& c : pid) {
                            c = static_cast<char>(
                                toupper(static_cast<unsigned char>(c))
                            );
                        }

                        SearchResult unsortedRes =
                            linearSearchByID(
                                *selectedLL,
                                pid
                            );

                        SearchResult sortedRes =
                            sortedLinearSearchByID(
                                *selectedLL,
                                pid
                            );

                        printSearchResults(
                            sortedRes,
                            "Patient ID == " + pid
                        );

                        printSearchComparison(
                            unsortedRes,
                            sortedRes
                        );
                    }

                    else if (searchOption == 2) {
                        while (true) {
                            cout << "\n------------------------------------------------------------\n";
                            cout << "                SEARCH BY CARE TYPE\n";
                            cout << "------------------------------------------------------------\n";
                            cout << " [1] Emergency\n";
                            cout << " [2] Inpatient\n";
                            cout << " [3] Outpatient\n";
                            cout << " [4] Routine Checkup\n";
                            cout << " [5] Vaccination\n";
                            cout << " [6] Rehabilitation\n";
                            cout << " [0] Back\n";

                            int ctChoice =
                                getMenuChoice(
                                    "Enter your choice: ",
                                    1,
                                    6
                                );

                            if (ctChoice == 0) {
                                break;
                            }

                            string careType;

                            if (ctChoice == 1) {
                                careType = "Emergency";
                            }
                            else if (ctChoice == 2) {
                                careType = "Inpatient";
                            }
                            else if (ctChoice == 3) {
                                careType = "Outpatient";
                            }
                            else if (ctChoice == 4) {
                                careType = "Routine Checkup";
                            }
                            else if (ctChoice == 5) {
                                careType = "Vaccination";
                            }
                            else {
                                careType = "Rehabilitation";
                            }

                            SearchResult result =
                                linearSearchByCareType(
                                    *selectedLL,
                                    careType
                                );

                            printSearchResults(
                                result,
                                "Care Type == " + careType
                            );

                            printSearchPerformanceSingle(result);
                            break;
                        }
                    }

                    else if (searchOption == 3) {
                        while (true) {
                            cout << "\n------------------------------------------------------------\n";
                            cout << "                SEARCH BY AGE GROUP\n";
                            cout << "------------------------------------------------------------\n";
                            cout << " [1] Pediatrics & Adolescents (0-17)\n";
                            cout << " [2] Young Adults / University Students (18-25)\n";
                            cout << " [3] Working Adults - Early Career (26-45)\n";
                            cout << " [4] Working Adults - Late Career (46-60)\n";
                            cout << " [5] Senior Citizens / Geriatric Care (61-100)\n";
                            cout << " [0] Back\n";

                            int groupChoice =
                                getMenuChoice(
                                    "Enter your choice: ",
                                    1,
                                    5
                                );

                            if (groupChoice == 0) {
                                break;
                            }

                            AgeGroup targetGroup =
                                static_cast<AgeGroup>(
                                    groupChoice - 1
                                );

                            SearchResult unsortedRes =
                                linearSearchByAgeGroup(
                                    *selectedLL,
                                    targetGroup
                                );

                            printSearchResults(
                                unsortedRes,
                                "Age Group == " +
                                    ageGroupLabel(targetGroup)
                            );

                            SinglyLinkedList sortedLL =
                                *selectedLL;

                            SortPerformanceMetrics metrics;

                            quickSortLinkedList(
                                sortedLL,
                                SORT_BY_AGE,
                                ASCENDING,
                                facName,
                                metrics
                            );

                            SearchResult sortedRes =
                                sortedLinearSearchByAgeGroup(
                                    sortedLL,
                                    targetGroup
                                );

                            printSearchComparison(
                                unsortedRes,
                                sortedRes
                            );

                            break;
                        }
                    }

                    else if (searchOption == 4) {
                        while (true) {
                            cout << "\n------------------------------------------------------------\n";
                            cout << "           SEARCH BY VISIT DURATION THRESHOLD\n";
                            cout << "------------------------------------------------------------\n";
                            cout << "Enter minimum stay duration in hours (-1 to go back): ";

                            int minHours;

                            if (!(cin >> minHours)) {
                                cout << "Invalid input. Please enter a number.\n";
                                cin.clear();
                                cin.ignore(
                                    numeric_limits<streamsize>::max(),
                                    '\n'
                                );
                                continue;
                            }

                            if (minHours == -1) {
                                break;
                            }

                            if (minHours < 0) {
                                cout << "Duration cannot be negative.\n";
                                continue;
                            }

                            SearchResult unsortedRes =
                                linearSearchByStayThreshold(
                                    *selectedLL,
                                    minHours
                                );

                            printSearchResults(
                                unsortedRes,
                                "Stay Duration > " +
                                    to_string(minHours) +
                                    " hours"
                            );

                            SinglyLinkedList sortedLL =
                                *selectedLL;

                            SortPerformanceMetrics metrics;

                            quickSortLinkedList(
                                sortedLL,
                                SORT_BY_VISIT_DURATION,
                                ASCENDING,
                                facName,
                                metrics
                            );

                            SearchResult sortedRes =
                                sortedLinearSearchByStayThreshold(
                                    sortedLL,
                                    minHours
                                );

                            printSearchComparison(
                                unsortedRes,
                                sortedRes
                            );

                            break;
                        }
                    }

                    else if (searchOption == 5) {
                        while (true) {
                            cout << "\n------------------------------------------------------------\n";
                            cout << "               SEARCH BY TOTAL COST RANGE\n";
                            cout << "------------------------------------------------------------\n";
                            cout << "Enter minimum cost in MYR (-1 to go back): ";

                            double minCost;

                            if (!(cin >> minCost)) {
                                cout << "Invalid input. Please enter a number.\n";
                                cin.clear();
                                cin.ignore(
                                    numeric_limits<streamsize>::max(),
                                    '\n'
                                );
                                continue;
                            }

                            if (minCost == -1) {
                                break;
                            }

                            if (minCost < 0) {
                                cout << "Minimum cost cannot be negative.\n";
                                continue;
                            }

                            cout << "Enter maximum cost in MYR: ";

                            double maxCost;

                            if (!(cin >> maxCost)) {
                                cout << "Invalid input. Please enter a number.\n";
                                cin.clear();
                                cin.ignore(
                                    numeric_limits<streamsize>::max(),
                                    '\n'
                                );
                                continue;
                            }

                            if (maxCost < 0) {
                                cout << "Maximum cost cannot be negative.\n";
                                continue;
                            }

                            if (minCost > maxCost) {
                                cout << "Minimum cost cannot exceed maximum cost.\n";
                                continue;
                            }

                            SearchResult unsortedRes =
                                linearSearchByTotalCostRange(
                                    *selectedLL,
                                    minCost,
                                    maxCost
                                );

                            printSearchResults(
                                unsortedRes,
                                "Total Cost between MYR " +
                                    to_string(
                                        static_cast<int>(minCost)
                                    ) +
                                    " and MYR " +
                                    to_string(
                                        static_cast<int>(maxCost)
                                    )
                            );

                            SinglyLinkedList sortedLL =
                                *selectedLL;

                            SortPerformanceMetrics metrics;

                            quickSortLinkedList(
                                sortedLL,
                                SORT_BY_TOTAL_COST,
                                ASCENDING,
                                facName,
                                metrics
                            );

                            SearchResult sortedRes =
                                sortedLinearSearchByTotalCostRange(
                                    sortedLL,
                                    minCost,
                                    maxCost
                                );

                            printSearchComparison(
                                unsortedRes,
                                sortedRes
                            );

                            break;
                        }
                    }
                }
            }
        }

        else if (mainChoice == 99) {
            cout << "\nProgram terminated successfully.\n";
        }

        else {
            cout << "\nInvalid choice. Please select 1, 2, 3, 4, 5, or 99.";
            continue;
        }
    }

    return 0;
}
