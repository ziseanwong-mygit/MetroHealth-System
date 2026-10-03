#ifndef BUBBLE_SORT_HPP
#define BUBBLE_SORT_HPP

#include "SortUtils.hpp"

inline void bubbleSortLinkedList(
    SinglyLinkedList& list,
    SortCriterion criterion,
    SortOrder order,
    const string& datasetName,
    SortPerformanceMetrics& metrics
) {
    int n = list.getSize();
    metrics.algorithmName = "Bubble Sort (Singly Linked List)";
    metrics.datasetName = datasetName;
    metrics.criterionName = getCriterionLabel(criterion);
    metrics.orderName = getOrderLabel(order);
    metrics.recordCount = n;
    metrics.comparisons = 0;
    metrics.swaps = 0;
    metrics.pointerOverheadBytes = static_cast<size_t>(n) * sizeof(Node*);
    metrics.memoryFootprintBytes = sizeof(SinglyLinkedList) + static_cast<size_t>(n) * sizeof(Node);
    metrics.timeComplexityBest = "O(N) - Linear (Early Break)";
    metrics.timeComplexityAvg = "O(N^2) - Quadratic";
    metrics.timeComplexityWorst = "O(N^2) - Quadratic";
    metrics.spaceComplexity = "O(1) - In-place Data Swap";
    metrics.accessComplexity = "O(N) Sequential Pointer Traversal";

    if (n <= 1 || list.getHead() == nullptr) {
        return;
    }

    auto startTime = chrono::high_resolution_clock::now();
    Node* endMarker = nullptr;
    bool swapped = true;

    while (swapped) {
        swapped = false;
        Node* current = list.getHead();
        while (current != nullptr && current->next != endMarker) {
            metrics.comparisons++;
            if (shouldSwapPatients(current->data, current->next->data, criterion, order)) {
                Patient temp = current->data;
                current->data = current->next->data;
                current->next->data = temp;
                metrics.swaps++;
                swapped = true;
            }
            current = current->next;
        }
        endMarker = current;
    }

    auto endTime = chrono::high_resolution_clock::now();
    chrono::duration<double, micro> elapsed = endTime - startTime;
    metrics.exeTimeMicroseconds = elapsed.count();
    metrics.exeTimeMilliseconds = metrics.exeTimeMicroseconds / 1000.0;
}

inline void runBubbleSortExperiment(
    const SinglyLinkedList& sourceList,
    const string& facilityName,
    SortCriterion criterion,
    SortOrder order = ASCENDING,
    bool showRecords = true,
    int recordLimit = 15
) {
    SinglyLinkedList copy = sourceList;
    SortPerformanceMetrics metrics;
    bubbleSortLinkedList(copy, criterion, order, facilityName, metrics);
    if (showRecords) {
        displaySortedPatients(copy, facilityName + " (" + getCriterionLabel(criterion) + ")", recordLimit);
    }
    displaySortingPerformance(metrics);
}

#endif
