#ifndef MERGE_SORT_HPP
#define MERGE_SORT_HPP

#include "SortUtils.hpp"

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

inline Node* mergeLinkedLists(
    Node* left,
    Node* right,
    SortCriterion criterion,
    SortOrder order,
    long long& comparisons,
    long long& movements
) {
    Patient dummyPatient;
    Node dummy(dummyPatient);
    Node* tail = &dummy;

    while (left != nullptr && right != nullptr) {
        comparisons++;
        if (comesBefore(left->data, right->data, criterion, order)) {
            tail->next = left;
            left = left->next;
        } else {
            tail->next = right;
            right = right->next;
        }
        tail = tail->next;
        movements++;
    }

    while (left != nullptr) {
        tail->next = left;
        left = left->next;
        tail = tail->next;
        movements++;
    }
    while (right != nullptr) {
        tail->next = right;
        right = right->next;
        tail = tail->next;
        movements++;
    }
    tail->next = nullptr;
    return dummy.next;
}

inline Node* mergeSortLinkedListHelper(
    Node* head,
    SortCriterion criterion,
    SortOrder order,
    long long& comparisons,
    long long& movements
) {
    if (head == nullptr || head->next == nullptr) return head;

    Node* middle = getMiddleNode(head);
    Node* rightHead = middle->next;
    middle->next = nullptr;

    Node* sortedLeft = mergeSortLinkedListHelper(head, criterion, order, comparisons, movements);
    Node* sortedRight = mergeSortLinkedListHelper(rightHead, criterion, order, comparisons, movements);
    return mergeLinkedLists(sortedLeft, sortedRight, criterion, order, comparisons, movements);
}

inline void mergeSortLinkedList(
    SinglyLinkedList& list,
    SortCriterion criterion,
    SortOrder order,
    const string& datasetName,
    SortPerformanceMetrics& metrics
) {
    int n = list.getSize();
    metrics.algorithmName = "Merge Sort (Singly Linked List)";
    metrics.datasetName = datasetName;
    metrics.criterionName = getCriterionLabel(criterion);
    metrics.orderName = getOrderLabel(order);
    metrics.recordCount = n;
    metrics.comparisons = 0;
    metrics.swaps = 0;
    metrics.pointerOverheadBytes = static_cast<size_t>(n) * sizeof(Node*);
    metrics.memoryFootprintBytes = sizeof(SinglyLinkedList) + static_cast<size_t>(n) * sizeof(Node);
    metrics.timeComplexityBest = "O(N log N) - Log-Linear";
    metrics.timeComplexityAvg = "O(N log N) - Log-Linear";
    metrics.timeComplexityWorst = "O(N log N) - Guaranteed";
    metrics.spaceComplexity = "O(log N) - Recursion Stack";
    metrics.accessComplexity = "O(N) Sequential Pointer Traversal";

    if (n <= 1 || list.getHead() == nullptr) return;

    auto startTime = chrono::high_resolution_clock::now();
    Node* sortedHead = mergeSortLinkedListHelper(list.getHead(), criterion, order, metrics.comparisons, metrics.swaps);
    list.setHead(sortedHead);
    auto endTime = chrono::high_resolution_clock::now();

    chrono::duration<double, micro> elapsed = endTime - startTime;
    metrics.exeTimeMicroseconds = elapsed.count();
    metrics.exeTimeMilliseconds = metrics.exeTimeMicroseconds / 1000.0;
}

inline void runMergeSortExperiment(
    const SinglyLinkedList& sourceList,
    const string& facilityName,
    SortCriterion criterion,
    SortOrder order = ASCENDING,
    bool showRecords = true,
    int recordLimit = 15
) {
    SinglyLinkedList copy = sourceList;
    SortPerformanceMetrics metrics;
    mergeSortLinkedList(copy, criterion, order, facilityName, metrics);
    if (showRecords) displaySortedPatients(copy, facilityName + " (" + getCriterionLabel(criterion) + ")", recordLimit);
    displaySortingPerformance(metrics);
}

#endif
