#include <iostream>
#include <string>
using namespace std;

//STATION (CIRCULAR LINKED LIST) 

struct Station {
    int id;
    string name;
    bool active;        //  station status
    Station* next;
};

Station* head = NULL;
int stationCounter = 1;

// PACKET (QUEUE)

struct Packet {
    string data;
    Packet* next;
};

Packet* front = NULL;
Packet* rear = NULL;

//  ADD STATION 

void addStation() {
    Station* newStation = new Station();
    newStation->id = stationCounter++;
    newStation->active = true;   // default ACTIVE

    cout << "Enter Station Name: ";
    cin.ignore();
    getline(cin, newStation->name);

    if (head == NULL) {
        head = newStation;
        newStation->next = head;
    } else {
        Station* temp = head;
        while (temp->next != head)
            temp = temp->next;

        temp->next = newStation;
        newStation->next = head;
    }

    cout << "Station Added Successfully! ID: " << newStation->id << endl;
}

//  DISPLAY STATIONS 

void displayStations() {
    if (head == NULL) {
        cout << "No stations in the network.\n";
        return;
    }

    Station* temp = head;
    cout << "\n--- Network Stations ---\n";
    do {
        cout << "ID: " << temp->id
             << ", Name: " << temp->name
             << ", Status: " << (temp->active ? "ACTIVE" : "INACTIVE") << endl;
        temp = temp->next;
    } while (temp != head);
}

//  CHANGE STATION STATUS

void changeStatus(bool status) {
    if (head == NULL) {
        cout << "No stations available.\n";
        return;
    }

    int id;
    cout << "Enter Station ID: ";
    cin >> id;

    Station* temp = head;
    do {
        if (temp->id == id) {
            temp->active = status;
            cout << "Station status updated successfully!\n";
            return;
        }
        temp = temp->next;
    } while (temp != head);

    cout << "Station Not Found!\n";
}

//  ADD DATA PACKET 

void addPacket() {
    Packet* p = new Packet();

    cout << "Enter Data Packet: ";
    cin.ignore();
    getline(cin, p->data);

    p->next = NULL;

    if (rear == NULL)
        front = rear = p;
    else {
        rear->next = p;
        rear = p;
    }

    cout << "Packet added to queue.\n";
}

// SEND PACKET

void sendPacket(string stationName) {
    if (front == NULL) {
        cout << "No packet to send.\n";
        return;
    }

    Packet* temp = front;
    front = front->next;

    if (front == NULL)
        rear = NULL;

    cout << "Data \"" << temp->data
         << "\" sent by station " << stationName << endl;

    delete temp;
}

//  TOKEN PASSING 

void passToken(int rounds) {
    if (head == NULL) {
        cout << "No stations in the network.\n";
        return;
    }

    Station* temp = head;
    cout << "\n--- Token Passing Simulation ---\n";

    for (int i = 0; i < rounds; i++) {
        cout << "\nRound " << i + 1 << endl;

        // Skip INACTIVE stations
        while (!temp->active) {
            cout << "Station " << temp->name << " is INACTIVE. Skipping...\n";
            temp = temp->next;
        }

        cout << "Token at ACTIVE Station -> " << temp->name << endl;

        if (front != NULL)
            sendPacket(temp->name);
        else
            cout << "No packet in queue.\n";

        temp = temp->next;
    }
}

//  MAIN FUNCTION 

int main() {
    int choice, rounds;

    do {
        cout << "\n===== Token Ring Network Simulation =====\n";
        cout << "1. Add Station\n";
        cout << "2. Display Stations\n";
        cout << "3. Mark Station as INACTIVE\n";
        cout << "4. Mark Station as ACTIVE\n";
        cout << "5. Add Data Packet\n";
        cout << "6. Simulate Token Passing\n";
        cout << "7. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addStation(); 
			break;
            case 2: displayStations();
		    break;
            case 3: changeStatus(false); 
			break;
            case 4: changeStatus(true); 
			break;
            case 5: addPacket(); 
			break;
            case 6:
                cout << "Enter number of rounds: ";
                cin >> rounds;
                passToken(rounds);
                break;
            case 7:
                cout << "Exiting Program...\n";
                break;
            default:
                cout << "Invalid Choice!\n";
        }
    } while (choice != 7);

    return 0;
}
