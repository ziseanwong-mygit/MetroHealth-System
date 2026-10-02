#ifndef MERGE_SORT_LL_HPP
#define MERGE_SORT_LL_HPP

#include "SortUtilsLL.hpp"

// ---------------------------Merge Sort Algorithm (Singly Linked List)---------------------------

// Internal helper: Find the middle node using slow/fast pointer technique
// Return the node just before the midpoint so can split cleanly
inline Node* getMiddleNode(Node* head) {
    if (head == nullptr) return nullptr;
    Node* slow = head;
    Node* fast = head->next;
    while (fast != nullptr && fast->next != nullptr) {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow;
}

// Internal merge step for singly linked list; return the head of the merged list
inline Node* mergeLinkedLists(
    Node* left, Node* right, SortCriterion criterion, SortOrder order, long long& comparisons, long long& swaps
) {
    Patient dummyPatient;
    Node dummy(dummyPatient);
    Node* tail = &dummy;

    while (left != nullptr && right != nullptr) {
        comparisons++;
        if (comesBefore(left->data, right->data, criterion, order)) {
            tail->next = left;
            left = left->next;
        }
        else {
            tail->next = right;
            right = right->next;
            swaps++;
        }
        tail = tail->next;
    }

    tail->next = (left != nullptr) ? left : right;

    return dummy.next;
}

// The main process to sort singly linked list using merge sort; returns the new head of the sorted list
inline Node* mergeSortLinkedListHelper(
    Node* head,SortCriterion criterion, SortOrder order, long long& comparisons, long long& swaps
) {
    // Base case: 0 or 1 node is already sorted
    if (head == nullptr || head->next == nullptr) return head;

    // Find the midpoint and split the list into two halves
    Node* mid = getMiddleNode(head);
    Node* rightHead = mid->next;
    mid->next = nullptr;

    // Recursively sort each half
    Node* sortedLeft = mergeSortLinkedListHelper(head, criterion, order, comparisons, swaps);
    Node* sortedRight = mergeSortLinkedListHelper(rightHead, criterion, order, comparisons, swaps);

    // Merge the two sorted halves
    return mergeLinkedLists(sortedLeft, sortedRight, criterion, order, comparisons, swaps);
}

// Recursively sort left or right partitions of the singly linked list
inline void mergeSortLinkedList(
    SinglyLinkedList& list, SortCriterion criterion, SortOrder order, const string& datasetName, SortPerformanceMetrics& metrics
) {
    int n = list.getSize();

    metrics.algorithmName = "Merge Sort (Singly Linked List)";
    metrics.datasetName = datasetName;
    metrics.criterionName = getCriterionLabel(criterion);
    metrics.orderName = getOrderLabel(order);
    metrics.recordCount = n;
    metrics.comparisons = 0;
    metrics.swaps = 0;
    metrics.pointerOverheadBytes = (size_t)n * sizeof(Node*);
    // Merge sort on a linked list needs no extra buffer — only the call stack
    metrics.memoryFootprintBytes = sizeof(SinglyLinkedList) + (size_t)n * sizeof(Node);

    metrics.timeComplexityBest = "O(N log N) - Log-Linear";
    metrics.timeComplexityAvg = "O(N log N) - Log-Linear";
    metrics.timeComplexityWorst = "O(N log N) - Guaranteed";
    metrics.spaceComplexity = "O(log N) - Recursion Stack";
    metrics.accessComplexity = "O(N) Pointer Mid Search";

    if (n <= 1 || list.getHead() == nullptr) {
        metrics.exeTimeMicroseconds = 0.0;
        metrics.exeTimeMilliseconds = 0.0;
        return;
    }

    auto startTime = chrono::high_resolution_clock::now();

    Node* sortedHead = mergeSortLinkedListHelper(
        list.getHead(), criterion, order, metrics.comparisons, metrics.swaps
    );

    list.setHead(sortedHead);

    auto endTime = chrono::high_resolution_clock::now();
    chrono::duration<double, micro> elapsedMicros = endTime - startTime;
    metrics.exeTimeMicroseconds = elapsedMicros.count();
    metrics.exeTimeMilliseconds = metrics.exeTimeMicroseconds / 1000.0;
}

// Function used by main.cpp to begin the sorting process and display results.
inline void runMergeSortExperiment(
    const SinglyLinkedList& sourceLL, const string& facilityName, SortCriterion criterion, sSortOrder order = ASCENDING, bool showRecords = true, int recordLimit = 15
) {
    // Deep copies so original datasets remain intact for other operations
    SinglyLinkedList llCopy = sourceLL;

    SortPerformanceMetrics llMetrics;

    mergeSortLinkedList(llCopy, criterion, order, facilityName, llMetrics);

    if (showRecords) {
        displaySortedPatientsLL(llCopy, facilityName + " (" + getCriterionLabel(criterion) + ")", recordLimit);
    }

    displaySortingComparisonTable(llMetrics);
}

#endif
