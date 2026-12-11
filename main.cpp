#include "Patient.h"
#include "heap.h"
#include "LinkedList.h"
#include <iostream>
#include <vector>
#include <ctime>

int main () {
    std::clock_t start, end;

    std::vector<Patient> patientArray = {
        Patient("Jay", 1),
        Patient("Angel", 2),
        Patient("Nora", 3),
        Patient("Amani", 4),
        Patient("Hasan", 3),
        Patient("Declan", 4),
        Patient("Ben", 4),
        Patient("Belle", 3),
        Patient("Celeste", 5),
        Patient("Alisa", 5)
    };

    // build arrays for Min-Heap and Linked List implementations
    TriageHeap patientHeap = TriageHeap();
    LinkedList patientLinkedList = LinkedList();
    patientHeap.build(patientArray);
    for (uint32_t i = 0; i < patientArray.size(); i++) {
        patientLinkedList.insert(patientArray[i]);
    }


    std::cout << "Original Patient Min-Heap: " << std::endl;
    patientHeap.printQueue();
    std::cout << std::endl;

    std::cout << "Original Patient Linked List: " << std::endl;
    patientLinkedList.printQueue();
    std::cout << std::endl;

    std::cout << "===============================================================" << std::endl;
    std::cout << "Insert Operation" << std::endl;
    std::cout << "Min-Heap Insert: Devin-1" << std::endl;
    start = std::clock();
    patientHeap.insert(Patient("Devin", 1));
    end = std::clock();
    std::cout << "Elapsed time: " << (double(end - start) / CLOCKS_PER_SEC) * 1000.0 << " ms" << std::endl;
    std::cout << std::endl;

    std::cout << "Linked List Insert: Devin-1" << std::endl;
    start = std::clock();
    patientLinkedList.insert(Patient("Devin", 1));
    end = std::clock();
    std::cout << "Elapsed time: " << (double(end - start) / CLOCKS_PER_SEC) * 1000.0 << " ms" << std::endl;
    patientLinkedList.printQueue();
    std::cout << std::endl;

    std::cout << "===============================================================" << std::endl;
    std::cout << "Delete Operation" << std::endl;
    std::cout << "Min-Heap Delete: Alisa-5" << std::endl;
    start = std::clock();
    patientHeap.remove(patientArray.back());
    end = std::clock();
    std::cout << "Elapsed time: " << (double(end - start) / CLOCKS_PER_SEC) * 1000.0 << " ms" << std::endl;
    std::cout << std::endl;

    std::cout << "Linked List Delete: Alisa-5" << std::endl;
    start = std::clock();
    patientLinkedList.remove(patientArray.back());
    end = std::clock();
    std::cout << "Elapsed time: " << (double(end - start) / CLOCKS_PER_SEC) * 1000.0 << " ms" << std::endl;
    patientLinkedList.printQueue();
    std::cout << std::endl;

    std::cout << "===============================================================" << std::endl;
    std::cout << "Find Min Operation" << std::endl;
    std::cout << "Min-Heap Find Min: " << std::endl;
    start = std::clock();
    Patient head = patientHeap.peekHead();
    end = std::clock();
    std::cout << "Min-Heap Min: " << head.getName() << "-" << head.getSeverity() << std::endl;
    std::cout << "Elapsed time: " << (double(end - start) / CLOCKS_PER_SEC) * 1000.0 << " ms" << std::endl;
    
    std::cout << "Linked List Find Min: " << std::endl;
    start = std::clock();
    patientLinkedList.seeMostUrgent();
    end = std::clock();
    std::cout << "Elapsed time: " << (double(end - start) / CLOCKS_PER_SEC) * 1000.0 << " ms" << std::endl;




}
