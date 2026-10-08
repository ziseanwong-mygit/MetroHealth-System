#include "Patient.hpp"
#include "DynamicArray.hpp"
#include "CSVParser.hpp"
#include "Demographics.hpp"
#include "SortUtils.hpp"
#include "BubbleSort.hpp"
#include "QuickSort.hpp"
#include "MergeSort.hpp"
#include "AllFacilitiesSort.hpp"
#include "SearchingArray.hpp"
#include "SearchUtilsArray.hpp"

#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

// ============================================================
// Helper Function: Display Patient Records
// ============================================================

void printPatientList(
    const DynamicArray& arr,
    const string& title,
    int limit = 15
) {
    cout << "\n==================================================================================================\n";
    cout << "                     PATIENT RECORDS: " << title << "\n";
    cout << "==================================================================================================\n";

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

    int count = (arr.getSize() < limit) ? arr.getSize() : limit;

    for (int i = 0; i < count; i++) {
        const Patient& patient = arr[i];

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
    }

    cout << "--------------------------------------------------------------------------------------------------\n";
    cout << "Total records loaded: " << arr.getSize() << " (Capacity: " << arr.getCapacity() << ")\n";

    if (arr.getSize() > limit) {
        cout << "Showing first " << limit << " records only.\n";
    }

    cout << "==================================================================================================\n";
}


// ============================================================
// Helper Function: Select Dataset
// ============================================================

const DynamicArray* selectDataset(
    int datasetChoice,
    const DynamicArray& facilityA,
    const DynamicArray& facilityB,
    const DynamicArray& facilityC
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


// ============================================================
// Helper Function: Dataset Name
// ============================================================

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


// ============================================================
// Helper Function: Ask User to Select Dataset
// ============================================================

int askDatasetChoice() {
    int datasetChoice;

    cout << "\nSelect Dataset:\n";
    cout << " [1] Facility A - General Hospital\n";
    cout << " [2] Facility B - University Medical Center\n";
    cout << " [3] Facility C - Community Clinic\n";
    cout << "Enter choice: ";

    cin >> datasetChoice;

    return datasetChoice;
}


// ============================================================
// Main Program
// ============================================================

int main() {

    // --------------------------------------------------------
    // Task 3: Create three dynamic arrays
    // --------------------------------------------------------

    DynamicArray facilityA;
    DynamicArray facilityB;
    DynamicArray facilityC;


    // --------------------------------------------------------
    // Load Dataset 1, Dataset 2, and Dataset 3
    // --------------------------------------------------------

    cout << "============================================================\n";
    cout << "      SMART HEALTHCARE & HOSPITAL PATIENT MANAGEMENT\n";
    cout << "             DYNAMIC ARRAY IMPLEMENTATION\n";
    cout << "============================================================\n";

    LoadPerformance loadPerformanceA;
    LoadPerformance loadPerformanceB;
    LoadPerformance loadPerformanceC;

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


    // --------------------------------------------------------
    // Check Dataset Loading
    // --------------------------------------------------------

    if (!loadedA || !loadedB || !loadedC) {
        cout << "\nERROR: One or more datasets could not be loaded.\n";
        cout << "Please make sure these files are in the same folder:\n";
        cout << " - dataset1 facility_a.csv\n";
        cout << " - dataset2 facility_b.csv\n";
        cout << " - dataset3_facility_c.csv\n";
        return 1;
    }

    cout << "\nAll datasets loaded successfully.\n";
    cout << "Facility A records: " << facilityA.getSize() << " (Capacity: " << facilityA.getCapacity() << ")\n";
    cout << "Facility B records: " << facilityB.getSize() << " (Capacity: " << facilityB.getCapacity() << ")\n";
    cout << "Facility C records: " << facilityC.getSize() << " (Capacity: " << facilityC.getCapacity() << ")\n";

    printLoadPerformanceComparison(
        loadPerformanceA,
        loadPerformanceB,
        loadPerformanceC
    );


    // --------------------------------------------------------
    // Main Menu
    // --------------------------------------------------------

    int mainChoice = 0;

    while (mainChoice != 99) {

        cout << "\n============================================================\n";
        cout << "        DYNAMIC ARRAY HEALTHCARE ANALYSIS SYSTEM\n";
        cout << "============================================================\n";
        cout << " [1] Record Review\n";
        cout << " [2] Patient Demographic & Billing Categorization\n";
        cout << " [3] Healthcare Expenditure & Service Analysis\n";
        cout << " [4] Sorting Experiments\n";
        cout << " [5] Searching Experiments\n";
        cout << " [99] Exit\n";
        cout << "============================================================\n";
        cout << "Enter your choice: ";

        if (!(cin >> mainChoice)) {
            cin.clear();

            string invalidInput;
            getline(cin, invalidInput);

            cout << "\nInvalid input. Please enter a number.\n";
            continue;
        }


        // ====================================================
        // OPTION 1: Record Review
        // ====================================================

        if (mainChoice == 1) {

            int datasetChoice = askDatasetChoice();

            const DynamicArray* selectedArr =
                selectDataset(
                    datasetChoice,
                    facilityA,
                    facilityB,
                    facilityC
                );

            if (selectedArr == nullptr) {
                cout << "\nInvalid dataset selection.\n";
                continue;
            }

            printPatientList(
                *selectedArr,
                getDatasetName(datasetChoice)
            );
        }


        // ====================================================
        // OPTION 2: Demographic & Billing Categorization
        // ====================================================

        else if (mainChoice == 2) {

            int datasetChoice = askDatasetChoice();

            const DynamicArray* selectedArr =
                selectDataset(
                    datasetChoice,
                    facilityA,
                    facilityB,
                    facilityC
                );

            if (selectedArr == nullptr) {
                cout << "\nInvalid dataset selection.\n";
                continue;
            }

            printDemographicReport(
                *selectedArr,
                getDatasetName(datasetChoice)
            );
        }


        // ====================================================
        // OPTION 3: Healthcare Expenditure & Service Analysis
        // ====================================================

        else if (mainChoice == 3) {

            int analysisChoice = 0;

            cout << "\n============================================================\n";
            cout << "      HEALTHCARE EXPENDITURE & SERVICE ANALYSIS\n";
            cout << "============================================================\n";
            cout << " [1] Total Medical Billing by Dataset\n";
            cout << " [2] Medical Cost Grouped by Care Type\n";
            cout << " [3] Dataset Expenditure & Visit Duration Comparison\n";
            cout << " [4] Age Group Expenditure Comparison\n";
            cout << " [5] Age Group Visit Duration Comparison\n";
            cout << " [6] Full Analysis Report\n";
            cout << "============================================================\n";
            cout << "Enter your choice: ";

            cin >> analysisChoice;


            // ------------------------------------------------
            // 3.1 Total Medical Billing by Dataset
            // ------------------------------------------------

            if (analysisChoice == 1) {

                printTotalBillingComparison(
                    facilityA,
                    facilityB,
                    facilityC
                );
            }


            // ------------------------------------------------
            // 3.2 Medical Cost Grouped by Care Type
            // ------------------------------------------------

            else if (analysisChoice == 2) {

                int datasetChoice = askDatasetChoice();

                const DynamicArray* selectedArr =
                    selectDataset(
                        datasetChoice,
                        facilityA,
                        facilityB,
                        facilityC
                    );

                if (selectedArr == nullptr) {
                    cout << "\nInvalid dataset selection.\n";
                    continue;
                }

                printCareTypeSummary(
                    *selectedArr,
                    getDatasetName(datasetChoice)
                );
            }


            // ------------------------------------------------
            // 3.3 Dataset Comparison
            // ------------------------------------------------

            else if (analysisChoice == 3) {

                printDatasetComparison(
                    facilityA,
                    facilityB,
                    facilityC
                );
            }


            // ------------------------------------------------
            // 3.4 Age Group Expenditure Comparison
            // ------------------------------------------------

            else if (analysisChoice == 4) {

                printAgeGroupExpenditureComparison(
                    facilityA,
                    facilityB,
                    facilityC
                );
            }


            // ------------------------------------------------
            // 3.5 Age Group Visit Duration Comparison
            // ------------------------------------------------

            else if (analysisChoice == 5) {

                printAgeGroupVisitDurationComparison(
                    facilityA,
                    facilityB,
                    facilityC
                );
            }


            // ------------------------------------------------
            // 3.6 Full Analysis
            // ------------------------------------------------

            else if (analysisChoice == 6) {

                cout << "\n================ FULL HEALTHCARE ANALYSIS ================\n";

                printTotalBillingComparison(
                    facilityA,
                    facilityB,
                    facilityC
                );

                printCareTypeSummary(
                    facilityA,
                    "Facility A - General Hospital"
                );

                printCareTypeSummary(
                    facilityB,
                    "Facility B - University Medical Center"
                );

                printCareTypeSummary(
                    facilityC,
                    "Facility C - Community Clinic"
                );

                printDatasetComparison(
                    facilityA,
                    facilityB,
                    facilityC
                );

                printAgeGroupExpenditureComparison(
                    facilityA,
                    facilityB,
                    facilityC
                );

                printAgeGroupVisitDurationComparison(
                    facilityA,
                    facilityB,
                    facilityC
                );
            }


            // ------------------------------------------------
            // Invalid Analysis Option
            // ------------------------------------------------

            else {

                cout << "\nInvalid analysis option.\n";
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

                SortOrder order = (orderChoice == 2) ? DESCENDING : ASCENDING;

                // Execute the chosen algorithm on the chosen dataset(s)
                if (algoChoice == 1) {
                    if (datasetChoice == 1) {
                        runBubbleSortExperiment(facilityA, "Facility A", criterion, order);
                    }
                    else if (datasetChoice == 2) {
                        runBubbleSortExperiment(facilityB, "Facility B", criterion, order);
                    }
                    else if (datasetChoice == 3) {
                        runBubbleSortExperiment(facilityC, "Facility C", criterion, order);
                    }
                    else if (datasetChoice == 4) {
                        runBubbleSortAllFacilities(facilityA, facilityB, facilityC, criterion, order);
                    }
                    else {
                        cout << "Invalid dataset selection.\n";
                    }
                }
                else if (algoChoice == 2) {
                    if (datasetChoice == 1) {
                        runQuickSortExperiment(facilityA, "Facility A", criterion, order);
                    }
                    else if (datasetChoice == 2) {
                        runQuickSortExperiment(facilityB, "Facility B", criterion, order);
                    }
                    else if (datasetChoice == 3) {
                        runQuickSortExperiment(facilityC, "Facility C", criterion, order);
                    }
                    else if (datasetChoice == 4) {
                        runQuickSortAllFacilities(facilityA, facilityB, facilityC, criterion, order);
                    }
                    else {
                        cout << "Invalid dataset selection.\n";
                    }
                }
                else if (algoChoice == 3) {
                    if (datasetChoice == 1) {
                        runMergeSortExperiment(facilityA, "Facility A", criterion, order);
                    }
                    else if (datasetChoice == 2) {
                        runMergeSortExperiment(facilityB, "Facility B", criterion, order);
                    }
                    else if (datasetChoice == 3) {
                        runMergeSortExperiment(facilityC, "Facility C", criterion, order);
                    }
                    else if (datasetChoice == 4) {
                        runMergeSortAllFacilities(facilityA, facilityB, facilityC, criterion, order);
                    }
                    else {
                        cout << "Invalid dataset selection.\n";
                    }
                }
                else if (algoChoice == 4) {
                    if (datasetChoice == 1) {
                        runAllAlgorithmsExperiment(facilityA, "Facility A", criterion, order);
                    }
                    else if (datasetChoice == 2) {
                        runAllAlgorithmsExperiment(facilityB, "Facility B", criterion, order);
                    }
                    else if (datasetChoice == 3) {
                        runAllAlgorithmsExperiment(facilityC, "Facility C", criterion, order);
                    }
                    else if (datasetChoice == 4) {
                        runAllAlgorithmsAllFacilities(facilityA, facilityB, facilityC, criterion, order);
                    }
                    else {
                        cout << "Invalid dataset selection.\n";
                    }
                }
            }
        }

        // ====================================================
        // OPTION 5: Searching Experiments
        // ====================================================

        else if (mainChoice == 5) {
            cout << "\n============================================================\n";
            cout << "                 DATASET SEARCHING EXPERIMENTS              \n";
            cout << "============================================================\n";

            cout << "\nSelect Dataset to Search:\n";
            cout << " [1] Facility A - General Hospital\n";
            cout << " [2] Facility B - University Medical Center\n";
            cout << " [3] Facility C - Community Clinic\n";
            cout << " [4] All 3 Facilities Combined\n";
            cout << "Enter choice (1-4): ";
            int datasetChoice = 0;
            cin >> datasetChoice;

            DynamicArray allFacilitiesArr;
            const DynamicArray* selectedArr = nullptr;
            string facName = "";

            if (datasetChoice >= 1 && datasetChoice <= 3) {
                selectedArr = selectDataset(datasetChoice, facilityA, facilityB, facilityC);
                facName = getDatasetName(datasetChoice);
            } else if (datasetChoice == 4) {
                allFacilitiesArr = combineAllFacilities(facilityA, facilityB, facilityC);
                selectedArr = &allFacilitiesArr;
                facName = "All 3 Facilities Combined";
            } else {
                cout << "\nInvalid dataset selection.\n";
                continue;
            }

            cout << "\nSelect a search criterion:\n";
            cout << " [1] Search by Patient ID (Unsorted Linear vs. Sorted Binary)\n";
            cout << " [2] Search by Care Type (Linear Search)\n";
            cout << " [3] Search by Age Group (Unsorted Linear vs. Sorted Jump Search)\n";
            cout << " [4] Search by Visit Duration Threshold (Unsorted Linear vs. Sorted Jump Search)\n";
            cout << " [5] Search by Total Cost Range (Unsorted Linear vs. Sorted Jump Search)\n";
            cout << "Enter choice (1-5): ";
            int searchOption = 0;
            cin >> searchOption;

            if (searchOption == 1) {
                cout << "\n------------------------------------------------------------\n";
                cout << "                SEARCH BY PATIENT ID                        \n";
                cout << "------------------------------------------------------------\n";
                cout << "Enter Patient ID (e.g., PT1010): ";
                string pid;
                cin >> pid;

                // Normalize input to uppercase (e.g., pt1010 -> PT1010)
                for (char& c : pid) {
                    c = static_cast<char>(toupper(static_cast<unsigned char>(c)));
                }

                SearchResultArray unsortedRes = linearSearchByID(*selectedArr, pid);
                SearchResultArray sortedRes = binarySearchByID(*selectedArr, pid);

                printSearchResults(sortedRes, "Patient ID == " + pid);
                printSearchComparison(unsortedRes, sortedRes);

            } else if (searchOption == 2) {
                cout << "\n------------------------------------------------------------\n";
                cout << "                SEARCH BY CARE TYPE                         \n";
                cout << "------------------------------------------------------------\n";
                cout << "Select Care Type:\n";
                cout << " [1] Emergency\n";
                cout << " [2] Inpatient\n";
                cout << " [3] Outpatient\n";
                cout << " [4] Routine Checkup\n";
                cout << " [5] Vaccination\n";
                cout << " [6] Rehabilitation\n";
                cout << "Enter choice (1-6): ";
                int ctChoice = 0;
                cin >> ctChoice;

                string ct;
                if (ctChoice == 1) {
                    ct = "Emergency";
                } else if (ctChoice == 2) {
                    ct = "Inpatient";
                } else if (ctChoice == 3) {
                    ct = "Outpatient";
                } else if (ctChoice == 4) {
                    ct = "Routine Checkup";
                } else if (ctChoice == 5) {
                    ct = "Vaccination";
                } else if (ctChoice == 6) {
                    ct = "Rehabilitation";
                } else {
                    cout << "\nInvalid Care Type selection.\n";
                    continue;
                }

                SearchResultArray res = linearSearchByCareType(*selectedArr, ct);
                printSearchResults(res, "Care Type == " + ct);
                printSearchPerformanceSingle(res);

            } else if (searchOption == 3) {
                cout << "\n------------------------------------------------------------\n";
                cout << "                SEARCH BY AGE GROUP                         \n";
                cout << "------------------------------------------------------------\n";
                cout << "Select Age Group:\n";
                cout << " [1] Pediatrics     (0 - 12 years)\n";
                cout << " [2] Young Adult    (13 - 25 years)\n";
                cout << " [3] Early Career   (26 - 40 years)\n";
                cout << " [4] Late Career    (41 - 60 years)\n";
                cout << " [5] Senior         (61+ years)\n";
                cout << "Enter choice (1-5): ";
                int gChoice = 0;
                cin >> gChoice;

                if (gChoice >= 1 && gChoice <= AGE_GROUP_COUNT) {
                    AgeGroup targetGroup = static_cast<AgeGroup>(gChoice - 1);

                    // 1. Unsorted search
                    SearchResultArray unsortedRes = linearSearchByAgeGroup(*selectedArr, targetGroup);
                    printSearchResults(unsortedRes, "Age Group == " + ageGroupLabel(targetGroup));

                    // 2. Sort copy by Age ascending
                    DynamicArray sortedArr = *selectedArr;
                    SortPerformanceMetrics metrics;
                    quickSortArray(sortedArr, SORT_BY_AGE, ASCENDING, facName, metrics);

                    // 3. Sorted Jump Search
                    SearchResultArray sortedRes = jumpSearchByAgeGroup(sortedArr, targetGroup);

                    // 4. Comparison Table
                    printSearchComparison(unsortedRes, sortedRes);
                } else {
                    cout << "\nInvalid Age Group selection.\n";
                }

            } else if (searchOption == 4) {
                cout << "\n------------------------------------------------------------\n";
                cout << "           SEARCH BY VISIT DURATION THRESHOLD               \n";
                cout << "------------------------------------------------------------\n";
                cout << "Enter Minimum Stay Duration in Hours (e.g. 1 to 150): ";
                int minHrs = 0;
                if (!(cin >> minHrs) || minHrs < 0) {
                    cin.clear();
                    string discard;
                    getline(cin, discard);
                    cout << "\nInvalid duration input.\n";
                    continue;
                }

                // 1. Unsorted search
                SearchResultArray unsortedRes = linearSearchByStayThreshold(*selectedArr, minHrs);
                printSearchResults(unsortedRes, "Stay Duration > " + to_string(minHrs) + " hours");

                // 2. Sort copy by Visit Duration ascending
                DynamicArray sortedArr = *selectedArr;
                SortPerformanceMetrics metrics;
                quickSortArray(sortedArr, SORT_BY_VISIT_DURATION, ASCENDING, facName, metrics);

                // 3. Sorted Jump Search
                SearchResultArray sortedRes = jumpSearchByStayThreshold(sortedArr, minHrs);

                // 4. Comparison Table
                printSearchComparison(unsortedRes, sortedRes);

            } else if (searchOption == 5) {
                cout << "\n------------------------------------------------------------\n";
                cout << "               SEARCH BY TOTAL COST RANGE                   \n";
                cout << "------------------------------------------------------------\n";
                cout << "Enter Minimum Total Cost in MYR (e.g. 0, 500, 2000): ";
                double minCost = 0.0;
                if (!(cin >> minCost) || minCost < 0) {
                    cin.clear();
                    string discard;
                    getline(cin, discard);
                    cout << "\nInvalid minimum cost input.\n";
                    continue;
                }

                cout << "Enter Maximum Total Cost in MYR (e.g. 1500, 5000, 30000): ";
                double maxCost = 0.0;
                if (!(cin >> maxCost) || maxCost < 0) {
                    cin.clear();
                    string discard;
                    getline(cin, discard);
                    cout << "\nInvalid maximum cost input.\n";
                    continue;
                }

                if (minCost > maxCost) {
                    cout << "\nInvalid range: Minimum cost cannot exceed Maximum cost.\n";
                    continue;
                }

                // 1. Unsorted search
                SearchResultArray unsortedRes = linearSearchByTotalCostRange(*selectedArr, minCost, maxCost);
                printSearchResults(unsortedRes, "Total Cost between MYR " + to_string((int)minCost) + " and MYR " + to_string((int)maxCost));

                // 2. Sort copy by Total Cost ascending
                DynamicArray sortedArr = *selectedArr;
                SortPerformanceMetrics metrics;
                quickSortArray(sortedArr, SORT_BY_TOTAL_COST, ASCENDING, facName, metrics);

                // 3. Sorted Jump Search
                SearchResultArray sortedRes = jumpSearchByTotalCostRange(sortedArr, minCost, maxCost);

                // 4. Comparison Table
                printSearchComparison(unsortedRes, sortedRes);

            } else {
                cout << "\nInvalid search option.\n";
            }
        }


        // ====================================================
        // OPTION 99: Exit
        // ====================================================

        else if (mainChoice == 99) {

            cout << "\nProgram terminated successfully.\n";
        }


        // ====================================================
        // Invalid Main Menu Choice
        // ====================================================

        else {

            cout << "\nInvalid choice. Please select 1, 2, 3, or 99.\n";
        }
    }

    return 0;
}
