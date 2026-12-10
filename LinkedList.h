#include <string>
#include "Patient.h"
#include <iostream>
using namespace std;

struct Node {
    Patient patient;
    Node* next;

    Node(Patient patient_) : patient(patient_), next(nullptr) {};
};

class LinkedList {
private:
    Node* head;
    Node* tail;

public:
    LinkedList() : head(nullptr), tail(nullptr) {}; // Constructor
    ~LinkedList() { // Destructor: free every node in the list
        Node* temp = head;
        while (temp) {
            Node* next = temp->next; // Save the next node before deleting the current one
            delete temp;
            temp = next;
        }
        head = nullptr;
        tail = nullptr;
    };

    void insert(const Patient &patient); // Insert patient into the queue based off of severity
    void remove(const Patient &patient); // Remove a patient from the queue
    void process(const Patient &patient); // Process a patient (remove them from the queue based off top priority)
    void seeMostUrgent(); // Show the patient with the highest priority inside the queue
    void printQueue(); // Print the patient list
};


/**
 * Insert a patient into the queue
 */
void LinkedList::insert(const Patient &patient) {
    Node* node = new Node(patient);

    // There is no node in the LinkedList
    if(!head) {
        head = node;
        tail = node;
        return;
    }

    int severity = node->patient.getSeverity();

    // If the new patient is more urgent than the most urgent patient (head), insert it at the front of the queue
    if (severity < head->patient.getSeverity()) {
        node->next = head;
        head = node;
        return;
    }

    // If the new patient is the least urgent so far, insert it at the end of the queue
    if (severity >= tail->patient.getSeverity()) {
        tail->next = node;
        tail = node;
        return;
    }

    Node* current = head;
    Node* prev = nullptr;
    while (current && current->patient.getSeverity() <= severity) {
        prev = current;
        current = current->next;
    }
    prev->next = node;
    node->next = current;
}

/**
 * Remove a patient from the queue
 * @param patient patient to be removed
 */
void LinkedList::remove(const Patient &patient) {

    // If there is no nodes in the LinkedList, no patients
    if (!head) return;

    // If the patient is stored in the head node
    if (head->patient.getName() == patient.getName()) {
        Node* temp = head;
        head = head->next;
        delete temp;
        return;
    }

    Node* temp = head;
    Node* prev = nullptr;
    while (temp && temp->patient.getName() != patient.getName()) { // Traverse through all the patients
        prev = temp;
        temp = temp->next;
    }

    if (!temp) return; // If no matching patient was found, return

    prev->next = temp-> next; // If the patient was found, delete it
    delete temp;
}

/**
 * Process a patient according to their severity.
 *
 * Because of the way patients are inserted inside the queue, the patient with the highest severity
 * is always at the root/head node.
 *
 * @param patient the patient to be processed in the queue.
 */
void LinkedList::process(const Patient &patient) {

    // Process the root/head node (patient) with the highest severity (the smallest index)
    Node* temp = head;
    head = head->next; // Re-assign head to be the next node in the list

    cout << "Processed " << temp->patient.getName() << " who has a severity index of " << temp->patient.getSeverity() << endl;

    delete temp;
}

/**
 * See the patient with the highest priority in the queue based off of severity and arrival.
 */
void LinkedList::seeMostUrgent() {

    cout << "Most Urgent Patient: " << head->patient.getName() << "Severity Index: " << head->patient.getSeverity();

}

/**
 * Prints the Emergency Room Triage System Queue.
 */
void LinkedList::printQueue() {

    // create a temp pointer
    Node* temp = head;


    int i = 0; // counter for each patient in list
    while (temp) {   // while temp does not equal the tail
        // print patient name and severity
        i++;
        cout << "(" << i << ") " << "Patient Name: " << temp->patient.getName() << ", Severity Index: " << temp->patient.getSeverity() << endl;
        temp = temp->next;
    }

}
