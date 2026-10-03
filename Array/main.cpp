#include "Patient.hpp"
#include "DynamicArray.hpp"
#include "CSVParser.hpp"
#include "Demographics.hpp"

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

    bool loadedA = loadCSV(
        "dataset1 facility_a.csv",
        facilityA
    );

    bool loadedB = loadCSV(
        "dataset2 facility_b.csv",
        facilityB
    );

    bool loadedC = loadCSV(
        "dataset3_facility_c.csv",
        facilityC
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
