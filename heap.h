#pragma once
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
#include "Patient.h"

struct HeapNode {
    Patient patient;
    uint64_t insertNum;
};

/**
 * Priority Queue implemented using a binary heap (implemented through arrays).
 */
class TriageHeap {
    private:
        std::vector<HeapNode> patientArray;
        uint64_t counter = 0;

        /**
         * Helper function that checks which node has priority by insertion
         * order when they have the same severity value.
         *
         * @param a first node
         * @param b second node
         * @returns true if a has higher priority than b, false otherwise
         */
        bool higherPriority(const HeapNode& a, const HeapNode& b) const {
            if (a.patient.getSeverity() != b.patient.getSeverity()) {
                return a.patient.getSeverity() < b.patient.getSeverity();
            }
            return a.insertNum < b.insertNum;
        }

        /**
         * Helper function that formats a patient as "Name-Severity".
         *
         * @param p patient to format
         * @return the formatted string
         */
        static std::string tag(const Patient& p) {
            return p.getName() + "-" + std::to_string(p.getSeverity());
        }

        /**
         * Helper function that prints one step of an operation: a short
         * description of what just happened, followed by the queue after it.
         *
         * @param step description of the step
         */
        void printStep(const std::string& step) const {
            std::cout << "  " << std::left << std::setw(32) << step;
            printQueue();
        }

        /**
         * Helper function to move up nodes when they are too far down.
         *
         * Swaps the node at index i with its parent as long as it has higher
         * priority than the parent.
         *
         * @param i index of the node to move up
         */
        void moveUp(size_t i) {
            while (i > 0) {
                // identify the node's parent
                size_t parent = (i - 1) / 2;
                // check if node has priority over its parent, break if not
                if (!higherPriority(patientArray[i], patientArray[parent])) break;
                // describe the swap before it happens, then swap the nodes
                std::string step = "swap " + tag(patientArray[i].patient) +
                                   " <-> " + tag(patientArray[parent].patient);
                std::swap(patientArray[i], patientArray[parent]);
                i = parent;
                // print queue after each pass
                printStep(step);
            }
        }

        /**
         * Helper function to move nodes down when they are too high up.
         *
         * Swaps the node at index i with its children as long as that child has
         * higher priority than it self.
         *
         * @param i index of the node to move down
         * @param verbose whether to print the queue after each swap
         */
        void moveDown(size_t i, bool verbose = true) {
            size_t n = patientArray.size();
            while (true) {
                // identify the left child and right child of node i
                size_t best = i, left = 2 * i + 1, right = 2 * i + 2;
                // check whether the left child has priority over the current node
                if (left < n && higherPriority(patientArray[left], patientArray[best])) {
                    best = left;
                }
                // check whether the right child has priority over the current node
                if (right < n && higherPriority(patientArray[right], patientArray[best])) {
                    best = right;
                }
                // break if neither left or right child nodes have priority
                if (best == i) break;
                // describe the swap before it happens, then swap the nodes
                std::string step = "swap " + tag(patientArray[i].patient) +
                                   " <-> " + tag(patientArray[best].patient);
                std::swap(patientArray[i], patientArray[best]);
                i = best;
                // print queue after each pass
                if (verbose) printStep(step);
            }
        }

        /**
         * Helper function to check if the queue is empty.
         *
         * @returns true if queue is empty, false otherwise
         */
        bool empty() const {
            return patientArray.empty();
        }

        /**
         * Helper function that returns the size of the queue.
         *
         * @return queue size
         */
        size_t size() const {
            return patientArray.size();
        }

    public:

        /**
         * Builds the queue from a pre-existing array of patients in O(n).
         *
         * Replaces any current contents. Patients are first copied in as-is
         * (insertion numbers follow array order, so ties in severity keep
         * that order), then every non-leaf node is moved down, starting from
         * the last parent and working back to the root (bottom-up heapify).
         *
         * @param pArray patients to build the queue from
         */
        void build(const std::vector<Patient>& pArray) {
            // copy patients into heap nodes, tagging each with an insertion number
            patientArray.clear();
            patientArray.reserve(pArray.size());
            for (const Patient& p : pArray) {
                patientArray.push_back({p, counter++});
            }
            // move down each parent node, from the last parent back to the root
            // (silently: building the queue prints nothing)
            for (size_t i = patientArray.size() / 2; i-- > 0; ) {
                moveDown(i, false);
            }
        }


        /**
         * Adds a patient to the queue.
         *
         * Patient is appended to the end of the queue, and moved up
         * to its correct position by priority.
         *
         * @param patient patient to be inserted into the queue
         */
        void insert(const Patient& patient) {
            // add patient to the end of the queue
            patientArray.push_back({patient, counter++});
            // print queue with the new patient at the end, before any swaps
            printStep("append " + tag(patient));
            // move patient up the tree to the correct spot
            moveUp(patientArray.size() - 1);
        }

        /**
         * Removes and returns the highest priority patient.
         *
         * The last node in the tree fills the root and is then
         * moved down, so the next priority patient moves to the top
         * to maintain the priority queue structure.
         *
         * @return the patient that was processed
         * @throw std::out_of_range if the queue is empty
         */
        Patient process() {
            // check if queue is empty
            if (patientArray.empty()) {
                throw std::out_of_range("Queue is empty.");
            }

            // select the highest priority patient
            Patient top = std::move(patientArray.front().patient);
            std::string step = "process " + tag(top);
            if (patientArray.size() > 1) {
                step += ", " + tag(patientArray.back().patient) + " to root";
                // move the tail patient to the head of the queue
                patientArray.front() = std::move(patientArray.back());
            }
            // remove old tail node copy
            patientArray.pop_back();
            // print queue with the tail at the root, before any swaps
            printStep(step);
            // move the new head down as needed to restore priority queue
            if (!patientArray.empty()) moveDown(0);
            return top;
        }

        /**
         * Removes any specific patient from the queue by name.
         *
         * The last node fills the gap, and is then moved up or
         * moved down as needed to restore the priority queue.
         *
         * @param patient patient to be removed from the queue
         * @returns true if the patient was found and removed, false otherwise
         */
        bool remove(const Patient& patient) {
            size_t i = 0;
            // search for a patient in the queue whose name matches
            while (i < patientArray.size() &&
                patientArray[i].patient.getName() != patient.getName()) {
                ++i;
            }
            // return false if patient was not found
            if (i == patientArray.size()) return false;

            std::string step = "remove " + tag(patientArray[i].patient);
            // move the tail node to the patient-to-be-removed's spot
            if (i != patientArray.size() - 1) {
                step += ", " + tag(patientArray.back().patient) + " fills gap";
                patientArray[i] = std::move(patientArray.back());
            }
            // remove old tail node copy
            patientArray.pop_back();
            // print queue with the gap filled, before any swaps
            printStep(step);
            // move node up and down as needed to restore priority queue
            if (i < patientArray.size()) {
                moveUp(i);
                moveDown(i);
            }
            return true;
        }

        /**
         * Helper function to view head of queue (min value) without removing it.
         *
         * @return patient at the head of the queue
         * @throw std::out_of_range if queue is empty
         */
        const Patient& peekHead() const {
            if (patientArray.empty()) {
                throw std::out_of_range("Queue is empty.");
            }
            return patientArray.front().patient;
        }

        /**
         * Helper function to print the entire queue without altering it.
         *
         * Levels of the tree are separated by " | ": the root, then its
         * 2 children, then their 4 children, and so on.
         * Prints "(empty)" if the queue is empty.
         */
        void printQueue() const {
            if (patientArray.empty()) {
                std::cout << "(empty)" << std::endl;
                return;
            }
            for (size_t i = 0; i < patientArray.size(); ++i) {
                // index i starts a new level when i + 1 is a power of 2
                if (i > 0 && ((i + 1) & i) == 0) std::cout << "| ";
                std::cout << tag(patientArray[i].patient) << " ";
            }
            std::cout << std::endl;
        }
};
