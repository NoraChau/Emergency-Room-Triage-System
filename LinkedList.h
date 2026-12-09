#include <string>
#include "Patient.h"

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
    ~LinkedList(); // Destructor

    void insert(const Patient &patient); // Insert patient into the queue based off of severity
    void remove(const Patient &patient); // Remove a patient from the queue
    void process(const Patient &patient); // Process a patient (remove them from the queue based off top priority)
    void peek(); // Show the patient with most priority
    void print(); // Print the patient list
};


/* Insert function */
void LinkedList::insert(const Patient &patient) {
    Node* node = new Node(patient);

    // There is no node in the LinkedList
    if(!head) {
        head = node;
        tail = node;
        return;
    }

    /* There is only one node in the LinkedList */
    if(!head->next) {
        head->next = node;
        tail = node;
        return;
    }

    /* 
     * If patient has Severity 5, automatically insert at the end. 
     * Arrival time is taken care of by FCFS basis. 
    */
    if(node->patient.getSeverity() == 5) {
        tail->next = node;
        tail = node;
        return;
    }

    Node* current = head;
    Node* prev = nullptr;
    while(current && current->patient.getSeverity() <= node->patient.getSeverity())  // Stops when the current node has higher Severity
    {
        prev = current;
        current = current->next;
    }
    prev->next = node;
    node->next = current;
    return;
}

/* Remove function */
void LinkedList::remove(const Patient &patient) { // Solves issue if a patient has the same name 
    
    // If there is no nodes in the LinkedList, no patients
    if (!head) return;

    // If the patient is stored in the head node
    if (&(head->patient) == &patient) {
        Node* temp = head;
        head = head->next;
        delete temp;
        return;
    }

    Node* temp = head;
    Node* prev = nullptr;
    while (temp && &(temp->patient) != &patient) { // Traverse through all the patients
        prev = temp;
        temp = temp->next;
    }

    if (!temp) return; // If no matching patient was found, return

    prev->next = temp-> next; // If the patient was found, delete it
    delete temp;
}

/* Process Function */
void LinkedList::process(const Patient &patient) {

}

/* Peek Function */
void LinkedList::peek() {

}

void LinkedList::print() {

}
