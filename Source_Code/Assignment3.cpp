/*
    Data Structures and Algorithms
    ASSIGNMENT 3: Emergency Ambulance Dispatch System

    Student Name : Muhammad Reyan Maqsood
    Roll Number  : F24-0969
    Section      : A

    Personalized values:
    RR = 69, T = 6, U = 9
    Number of records N = 8 + (69 mod 5) = 12
    Record IDs = 6901 to 6912
    VIP ID = 6999
    Existing Search ID = 6910
    Missing Search ID = 6900

    All data structures in this program are implemented manually.
*/

#include <ctime>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>

using namespace std;

const int RR = 69;
const int T = 6;
const int U = 9;
const int TOTAL_RECORDS = 12;

struct Record {
    string id;
    string patientName;
    string emergencyType;
    string pickupLocation;
    string destinationHospital;
    int priority;
    int arrivalOrder;

    Record() : priority(3), arrivalOrder(0) {}
};

string twoDigit(int number) {
    if (number < 10) {
        return "0" + to_string(number);
    }
    return to_string(number);
}

void printBanner() {
    time_t now = time(nullptr);
    tm* localTime = localtime(&now);

    cout << "========================================================\n";
    cout << "            DATA STRUCTURES AND ALGORITHMS\n";
    cout << "                       ASSIGNMENT 3\n\n";
    cout << "Student Name : Muhammad Reyan Maqsood\n";
    cout << "Roll Number  : F24-0969\n";

    if (localTime != nullptr) {
        cout << "Date         : " << put_time(localTime, "%d-%m-%Y") << "\n";
        cout << "Time         : " << put_time(localTime, "%H:%M:%S") << "\n";
    }

    cout << "========================================================\n";
}

void pauseForScreenshot() {
    cout << "\nPress Enter to continue...";
    string dummy;
    getline(cin, dummy);
}

void printSectionTitle(const string& title) {
    cout << "\n--------------------------------------------------------\n";
    cout << title << "\n";
    cout << "Emergency Ambulance Dispatch System | Sialkot\n";
    cout << "--------------------------------------------------------\n";
}

void printRecordTableHeader() {
    cout << left
         << setw(7) << "ID"
         << setw(25) << "Patient Name"
         << setw(5) << "Pri"
         << setw(23) << "Emergency Type"
         << setw(17) << "Pickup Location"
         << "Destination Hospital\n";
    cout << "------------------------------------------------------------------------------------------------\n";
}

void printRecordRow(const Record& record) {
    cout << left
         << setw(7) << record.id
         << setw(25) << record.patientName
         << setw(5) << record.priority
         << setw(23) << record.emergencyType
         << setw(17) << record.pickupLocation
         << record.destinationHospital << "\n";
}

void printRecordDetails(const Record& record) {
    cout << "ID: " << record.id
         << " | Patient: " << record.patientName
         << " | Priority: " << record.priority << "\n";
    cout << "Emergency: " << record.emergencyType
         << " | Pickup: " << record.pickupLocation
         << " | Destination: " << record.destinationHospital << "\n";
}

void createRecords(Record records[]) {
    string patientNames[TOTAL_RECORDS] = {
        "Muhammad Reyan Maqsood",
        "Ahmed Raza",
        "Fatima Noor",
        "Ali Hamza",
        "Ayesha Khan",
        "Usman Tariq",
        "Zainab Iqbal",
        "Bilal Ahmad",
        "Maryam Aslam",
        "Hassan Ali",
        "Iqra Shahid",
        "Hamza Yousaf"
    };

    string emergencyTypes[TOTAL_RECORDS] = {
        "Scheduled transfer",
        "Fractured leg",
        "Heart attack",
        "Dialysis transport",
        "Severe abdominal pain",
        "Road accident injury",
        "Minor injury",
        "Asthma attack",
        "Breathing difficulty",
        "Routine checkup",
        "High fever",
        "Stroke symptoms"
    };

    string pickupLocations[TOTAL_RECORDS] = {
        "Sialkot Cantt",
        "Paris Road",
        "Kashmir Road",
        "Ugoki",
        "Sambrial Road",
        "Daska Road",
        "Model Town",
        "Wazirabad Road",
        "Fateh Garh",
        "Rangpura",
        "Shahabpura",
        "Hajipura"
    };

    string destinationHospitals[TOTAL_RECORDS] = {
        "Allama Iqbal Hospital",
        "Sardar Begum Hospital",
        "Allama Iqbal Hospital",
        "Islam Central Hospital",
        "Sardar Begum Hospital",
        "Allama Iqbal Hospital",
        "Sialkot Medical Complex",
        "Islam Central Hospital",
        "Allama Iqbal Hospital",
        "Sardar Begum Hospital",
        "Islam Central Hospital",
        "Allama Iqbal Hospital"
    };

    for (int k = 1; k <= TOTAL_RECORDS; k++) {
        records[k - 1].id = to_string(RR) + twoDigit(k);
        records[k - 1].patientName = patientNames[k - 1];
        records[k - 1].emergencyType = emergencyTypes[k - 1];
        records[k - 1].pickupLocation = pickupLocations[k - 1];
        records[k - 1].destinationHospital = destinationHospitals[k - 1];

        // Priority(k) = ((k x (U + 2) + T) mod 3) + 1
        records[k - 1].priority = ((k * (U + 2) + T) % 3) + 1;
        records[k - 1].arrivalOrder = k;
    }
}

Record createVipRecord() {
    Record vip;
    vip.id = to_string(RR) + "99";
    vip.patientName = "Ch. Abdul Rehman";
    vip.emergencyType = "Critical chest pain";
    vip.pickupLocation = "Sialkot Cantt";
    vip.destinationHospital = "Allama Iqbal Hospital";
    vip.priority = 1;
    vip.arrivalOrder = 13;
    return vip;
}

void displayAllRecords(Record records[]) {
    printBanner();
    printSectionTitle("PERSONALIZED AMBULANCE RECORDS");
    cout << "RR = 69, T = 6, U = 9\n";
    cout << "N = 8 + (69 mod 5) = 12 records\n";
    cout << "Priority 1 = Highest, Priority 2 = Medium, Priority 3 = Normal\n\n";

    printRecordTableHeader();
    for (int i = 0; i < TOTAL_RECORDS; i++) {
        printRecordRow(records[i]);
    }

    cout << "\nVIP Record:\n";
    printRecordDetails(createVipRecord());
    pauseForScreenshot();
}

/*
    PART 1: Queue using a singly linked list.
    Enqueue is performed at the rear and dequeue is performed
    from the front, so the queue follows FIFO order.
*/
struct SinglyNode {
    Record data;
    SinglyNode* next;

    explicit SinglyNode(const Record& record) : data(record), next(nullptr) {}
};

class LinkedQueue {
private:
    SinglyNode* frontNode;
    SinglyNode* rearNode;
    int currentSize;

public:
    LinkedQueue() : frontNode(nullptr), rearNode(nullptr), currentSize(0) {}

    ~LinkedQueue() {
        Record removed;
        while (dequeue(removed)) {
            // Continue removing nodes until the queue is empty.
        }
    }

    bool isEmpty() const {
        return frontNode == nullptr;
    }

    int size() const {
        return currentSize;
    }

    void enqueue(const Record& record) {
        SinglyNode* newNode = new SinglyNode(record);

        if (rearNode == nullptr) {
            frontNode = rearNode = newNode;
        } else {
            rearNode->next = newNode;
            rearNode = newNode;
        }
        currentSize++;
    }

    bool dequeue(Record& removedRecord) {
        if (isEmpty()) {
            return false;
        }

        SinglyNode* temp = frontNode;
        removedRecord = temp->data;
        frontNode = frontNode->next;

        if (frontNode == nullptr) {
            rearNode = nullptr;
        }

        delete temp;
        currentSize--;
        return true;
    }

    bool front(Record& frontRecord) const {
        if (isEmpty()) {
            return false;
        }
        frontRecord = frontNode->data;
        return true;
    }

    bool rear(Record& rearRecord) const {
        if (isEmpty()) {
            return false;
        }
        rearRecord = rearNode->data;
        return true;
    }

    void display() const {
        if (isEmpty()) {
            cout << "Queue is empty.\n";
            return;
        }

        printRecordTableHeader();
        SinglyNode* temp = frontNode;
        while (temp != nullptr) {
            printRecordRow(temp->data);
            temp = temp->next;
        }
    }
};

void runQueuePart(Record records[]) {
    LinkedQueue queue;

    printBanner();
    printSectionTitle("PART 1: QUEUE USING SINGLY LINKED LIST");

    for (int i = 0; i < TOTAL_RECORDS; i++) {
        queue.enqueue(records[i]);
    }

    cout << "All 12 ambulance requests inserted into the queue.\n";
    cout << "Queue order from FRONT to REAR:\n\n";
    queue.display();
    cout << "\nCurrent queue size: " << queue.size() << "\n";
    pauseForScreenshot();

    for (int i = 1; i <= 3; i++) {
        Record removed;
        queue.dequeue(removed);

        cout << "\nDequeue operation " << i << ":\n";
        cout << "Ambulance dispatched for:\n";
        printRecordDetails(removed);

        Record frontRecord;
        Record rearRecord;
        if (queue.front(frontRecord)) {
            cout << "New FRONT: " << frontRecord.id << " - "
                 << frontRecord.patientName << "\n";
        }
        if (queue.rear(rearRecord)) {
            cout << "Current REAR: " << rearRecord.id << " - "
                 << rearRecord.patientName << "\n";
        }
        cout << "Current queue size: " << queue.size() << "\n";
        pauseForScreenshot();
    }

    cout << "\nRemoving the remaining records to demonstrate an empty queue:\n";
    Record removed;
    bool first = true;
    while (queue.dequeue(removed)) {
        if (!first) {
            cout << " -> ";
        }
        cout << removed.id;
        first = false;
    }

    cout << "\n\nQueue size after removing all records: " << queue.size() << "\n";
    cout << "isEmpty() returned: " << (queue.isEmpty() ? "true" : "false") << "\n";

    if (!queue.dequeue(removed)) {
        cout << "Dequeue attempted on an empty queue: No record is available to dispatch.\n";
    }
    pauseForScreenshot();
}

/*
    PART 2: Priority queue using a sorted singly linked list.
    A smaller priority number is placed nearer to the front.
    When priorities are equal, the new record is inserted after
    the existing records with the same priority. This preserves
    arrival order for equal-priority records.
*/
class PriorityQueue {
private:
    SinglyNode* head;
    int currentSize;

public:
    PriorityQueue() : head(nullptr), currentSize(0) {}

    ~PriorityQueue() {
        Record removed;
        while (dequeue(removed)) {
            // Continue removing nodes until the priority queue is empty.
        }
    }

    bool isEmpty() const {
        return head == nullptr;
    }

    int size() const {
        return currentSize;
    }

    void enqueue(const Record& record) {
        SinglyNode* newNode = new SinglyNode(record);

        if (head == nullptr || record.priority < head->data.priority) {
            newNode->next = head;
            head = newNode;
        } else {
            SinglyNode* temp = head;

            // <= keeps earlier records before later records
            // when both records have the same priority.
            while (temp->next != nullptr &&
                   temp->next->data.priority <= record.priority) {
                temp = temp->next;
            }

            newNode->next = temp->next;
            temp->next = newNode;
        }
        currentSize++;
    }

    bool dequeue(Record& removedRecord) {
        if (isEmpty()) {
            return false;
        }

        SinglyNode* temp = head;
        removedRecord = temp->data;
        head = head->next;
        delete temp;
        currentSize--;
        return true;
    }

    void display() const {
        if (isEmpty()) {
            cout << "Priority queue is empty.\n";
            return;
        }

        SinglyNode* temp = head;
        int count = 0;

        while (temp != nullptr) {
            if (count > 0) {
                cout << " -> ";
            }
            if (count > 0 && count % 4 == 0) {
                cout << "\n";
            }
            cout << temp->data.id << "(P" << temp->data.priority << ")";
            temp = temp->next;
            count++;
        }
        cout << "\n";
    }
};

void runPriorityQueuePart(Record records[]) {
    PriorityQueue priorityQueue;

    printBanner();
    printSectionTitle("PART 2: PRIORITY QUEUE USING SORTED LINKED LIST");
    cout << "Priority 1 is served first, then Priority 2, then Priority 3.\n";
    cout << "Equal-priority records are served in arrival order.\n";

    for (int i = 0; i < TOTAL_RECORDS; i++) {
        priorityQueue.enqueue(records[i]);

        cout << "\nInserted " << records[i].id << " - "
             << records[i].patientName
             << " (Priority " << records[i].priority << ")\n";
        cout << "Priority queue after insertion " << (i + 1) << ":\n";
        priorityQueue.display();
        pauseForScreenshot();
    }

    cout << "\nServing all records from the priority queue:\n";
    Record served;
    int servingNumber = 1;
    string servingOrder;

    while (priorityQueue.dequeue(served)) {
        cout << servingNumber << ". " << served.id << " - "
             << served.patientName
             << " (Priority " << served.priority << ")\n";

        if (servingNumber > 1) {
            servingOrder += " -> ";
        }
        servingOrder += served.id;
        servingNumber++;
    }

    cout << "\nComplete serving order:\n" << servingOrder << "\n";
    cout << "Priority queue size after serving all records: "
         << priorityQueue.size() << "\n";
    pauseForScreenshot();
}

/*
    PART 3: Deque using a doubly linked list.
    Records can be inserted and removed from both ends.
*/
struct DoublyNode {
    Record data;
    DoublyNode* previous;
    DoublyNode* next;

    explicit DoublyNode(const Record& record)
        : data(record), previous(nullptr), next(nullptr) {}
};

class LinkedDeque {
private:
    DoublyNode* frontNode;
    DoublyNode* rearNode;
    int currentSize;

public:
    LinkedDeque() : frontNode(nullptr), rearNode(nullptr), currentSize(0) {}

    ~LinkedDeque() {
        Record removed;
        while (deleteFront(removed)) {
            // Continue removing nodes until the deque is empty.
        }
    }

    bool isEmpty() const {
        return frontNode == nullptr;
    }

    int size() const {
        return currentSize;
    }

    void insertFront(const Record& record) {
        DoublyNode* newNode = new DoublyNode(record);

        if (frontNode == nullptr) {
            frontNode = rearNode = newNode;
        } else {
            newNode->next = frontNode;
            frontNode->previous = newNode;
            frontNode = newNode;
        }
        currentSize++;
    }

    void insertRear(const Record& record) {
        DoublyNode* newNode = new DoublyNode(record);

        if (rearNode == nullptr) {
            frontNode = rearNode = newNode;
        } else {
            newNode->previous = rearNode;
            rearNode->next = newNode;
            rearNode = newNode;
        }
        currentSize++;
    }

    bool deleteFront(Record& removedRecord) {
        if (isEmpty()) {
            return false;
        }

        DoublyNode* temp = frontNode;
        removedRecord = temp->data;
        frontNode = frontNode->next;

        if (frontNode == nullptr) {
            rearNode = nullptr;
        } else {
            frontNode->previous = nullptr;
        }

        delete temp;
        currentSize--;
        return true;
    }

    bool deleteRear(Record& removedRecord) {
        if (isEmpty()) {
            return false;
        }

        DoublyNode* temp = rearNode;
        removedRecord = temp->data;
        rearNode = rearNode->previous;

        if (rearNode == nullptr) {
            frontNode = nullptr;
        } else {
            rearNode->next = nullptr;
        }

        delete temp;
        currentSize--;
        return true;
    }

    void display() const {
        if (isEmpty()) {
            cout << "Deque is empty.\n";
            return;
        }

        DoublyNode* temp = frontNode;
        int count = 0;

        cout << "FRONT: ";
        while (temp != nullptr) {
            if (count > 0) {
                cout << " <-> ";
            }
            if (count > 0 && count % 4 == 0) {
                cout << "\n       ";
            }
            cout << temp->data.id << "(P" << temp->data.priority << ")";
            temp = temp->next;
            count++;
        }
        cout << " :REAR\n";
    }
};

void runDequePart(Record records[]) {
    LinkedDeque deque;
    Record vip = createVipRecord();

    printBanner();
    printSectionTitle("PART 3: DEQUE USING DOUBLY LINKED LIST");

    for (int i = 0; i < TOTAL_RECORDS; i++) {
        deque.insertRear(records[i]);
        cout << "\ninsertRear(" << records[i].id << ") completed.\n";
        deque.display();
        pauseForScreenshot();
    }

    deque.insertFront(vip);
    cout << "\nVIP record inserted at the FRONT:\n";
    printRecordDetails(vip);
    deque.display();
    cout << "Deque size: " << deque.size() << "\n";
    pauseForScreenshot();

    Record removed;
    deque.deleteRear(removed);
    cout << "\ndeleteRear() removed the most recent original record:\n";
    printRecordDetails(removed);
    deque.display();
    cout << "Deque size: " << deque.size() << "\n";
    pauseForScreenshot();

    deque.deleteFront(removed);
    cout << "\ndeleteFront() dispatched the VIP record from the FRONT:\n";
    printRecordDetails(removed);
    deque.display();
    cout << "Deque size: " << deque.size() << "\n";
    pauseForScreenshot();

    deque.insertRear(vip);
    cout << "\nExtra both-ends demonstration: insertRear() added VIP ID "
         << vip.id << " at the REAR.\n";
    deque.display();
    cout << "Deque size: " << deque.size() << "\n";
    pauseForScreenshot();
}

/*
    PART 4: Linear search, manual sorting and binary search.
*/
int linearSearch(Record records[], int totalRecords, const string& searchId,
                 int& comparisons) {
    comparisons = 0;

    for (int i = 0; i < totalRecords; i++) {
        comparisons++;
        if (records[i].id == searchId) {
            return i;
        }
    }
    return -1;
}

void bubbleSortById(Record records[], int totalRecords) {
    for (int i = 0; i < totalRecords - 1; i++) {
        bool swapped = false;

        for (int j = 0; j < totalRecords - i - 1; j++) {
            if (records[j].id > records[j + 1].id) {
                Record temp = records[j];
                records[j] = records[j + 1];
                records[j + 1] = temp;
                swapped = true;
            }
        }

        if (!swapped) {
            break;
        }
    }
}

int binarySearch(Record records[], int totalRecords, const string& searchId,
                 int& comparisons) {
    int low = 0;
    int high = totalRecords - 1;
    comparisons = 0;

    cout << "Binary search iterations for ID " << searchId << ":\n";
    cout << left << setw(12) << "Iteration"
         << setw(10) << "Low"
         << setw(10) << "Mid"
         << setw(10) << "High"
         << "Mid ID\n";

    while (low <= high) {
        int mid = low + (high - low) / 2;
        comparisons++;

        cout << left << setw(12) << comparisons
             << setw(10) << low
             << setw(10) << mid
             << setw(10) << high
             << records[mid].id << "\n";

        if (records[mid].id == searchId) {
            return mid;
        } else if (searchId < records[mid].id) {
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }

    return -1;
}

void displayRecordIds(Record records[], int totalRecords) {
    for (int i = 0; i < totalRecords; i++) {
        if (i > 0) {
            cout << " -> ";
        }
        if (i > 0 && i % 6 == 0) {
            cout << "\n";
        }
        cout << records[i].id;
    }
    cout << "\n";
}

void runSearchingPart(Record records[]) {
    printBanner();
    printSectionTitle("PART 4: LINEAR SEARCH AND BINARY SEARCH");

    cout << "Original record IDs stored in the array:\n";
    displayRecordIds(records, TOTAL_RECORDS);

    string existingId;
    string missingId;

    cout << "\nEnter the existing Search ID (6910): ";
    getline(cin, existingId);

    cout << "Enter the missing Search ID (6900): ";
    getline(cin, missingId);

    int comparisons = 0;
    int index = linearSearch(records, TOTAL_RECORDS, existingId, comparisons);

    cout << "\nLinear search for existing ID " << existingId << ":\n";
    if (index != -1) {
        cout << "Result: Record found at array index " << index << ".\n";
        printRecordDetails(records[index]);
    } else {
        cout << "Result: Record not found.\n";
    }
    cout << "Comparisons performed: " << comparisons << "\n";

    index = linearSearch(records, TOTAL_RECORDS, missingId, comparisons);
    cout << "\nLinear search for missing ID " << missingId << ":\n";
    if (index != -1) {
        cout << "Result: Record found at array index " << index << ".\n";
        printRecordDetails(records[index]);
    } else {
        cout << "Result: Record not found.\n";
    }
    cout << "Comparisons performed: " << comparisons << "\n";
    pauseForScreenshot();

    Record sortedRecords[TOTAL_RECORDS];
    for (int i = 0; i < TOTAL_RECORDS; i++) {
        sortedRecords[i] = records[i];
    }

    bubbleSortById(sortedRecords, TOTAL_RECORDS);

    cout << "\nArray sorted in ascending order of Record ID using bubble sort:\n";
    displayRecordIds(sortedRecords, TOTAL_RECORDS);

    index = binarySearch(sortedRecords, TOTAL_RECORDS, existingId, comparisons);
    if (index != -1) {
        cout << "Result: Record found at array index " << index << ".\n";
        printRecordDetails(sortedRecords[index]);
    } else {
        cout << "Result: Record not found.\n";
    }
    cout << "Comparisons performed: " << comparisons << "\n";

    cout << "\n";
    index = binarySearch(sortedRecords, TOTAL_RECORDS, missingId, comparisons);
    if (index != -1) {
        cout << "Result: Record found at array index " << index << ".\n";
        printRecordDetails(sortedRecords[index]);
    } else {
        cout << "Result: Record not found.\n";
    }
    cout << "Comparisons performed: " << comparisons << "\n";
    pauseForScreenshot();
}

void displayMenu() {
    cout << "\n========================================================\n";
    cout << "       EMERGENCY AMBULANCE DISPATCH SYSTEM MENU\n";
    cout << "========================================================\n";
    cout << "1. Display Personalized Records\n";
    cout << "2. Part 1 - Queue Using Singly Linked List\n";
    cout << "3. Part 2 - Priority Queue Using Sorted Linked List\n";
    cout << "4. Part 3 - Deque Using Doubly Linked List\n";
    cout << "5. Part 4 - Linear Search and Binary Search\n";
    cout << "0. Exit\n";
    cout << "Enter your choice: ";
}

int main() {
    Record records[TOTAL_RECORDS];
    createRecords(records);

    printBanner();

    int choice;
    do {
        displayMenu();

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number from the menu.\n";
            choice = -1;
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
            case 1:
                displayAllRecords(records);
                break;
            case 2:
                runQueuePart(records);
                break;
            case 3:
                runPriorityQueuePart(records);
                break;
            case 4:
                runDequePart(records);
                break;
            case 5:
                runSearchingPart(records);
                break;
            case 0:
                cout << "\nProgram ended successfully.\n";
                break;
            default:
                cout << "\nInvalid choice. Please select a valid menu option.\n";
                break;
        }
    } while (choice != 0);

    return 0;
}
