
#include <iostream>
#include <vector>
#include <queue>
#include <string>
#include <memory>
#include <utility>

using namespace std;

// =====================================
// Base Class: Device
// =====================================

class Device {

private:
    int id;
    string name;
    bool active;

public:

    Device(int i, string n) {
        id = i;
        name = n;
        active = true;
    }

    virtual ~Device() {}

    int getId() const {
        return id;
    }

    string getName() const {
        return name;
    }

    bool isActive() const {
        return active;
    }

    void fail() {
        active = false;
    }

    void restore() {
        active = true;
    }

    virtual void displayInfo() const {
        cout << "ID: " << id
             << " | Name: " << name;
    }
};

// =====================================
// Derived Class: Computer
// =====================================

class Computer : public Device {

public:

    Computer(int id, string name)
        : Device(id, name) {}

    void displayInfo() const override {
        cout << "Computer - ";
        Device::displayInfo();

        cout << " | Status: "
             << (isActive() ? "Active" : "Failed")
             << endl;
    }
};

// =====================================
// Derived Class: Router
// =====================================

class Router : public Device {

public:

    Router(int id, string name)
        : Device(id, name) {}

    void displayInfo() const override {
        cout << "Router - ";
        Device::displayInfo();

        cout << " | Status: "
             << (isActive() ? "Active" : "Failed")
             << endl;
    }
};

// =====================================
// Derived Class: Server
// =====================================

class Server : public Device {

public:

    Server(int id, string name)
        : Device(id, name) {}

    void displayInfo() const override {
        cout << "Server - ";
        Device::displayInfo();

        cout << " | Status: "
             << (isActive() ? "Active" : "Failed")
             << endl;
    }
};

// =====================================
// Connection Class
// =====================================

class Connection {

private:
    int from;
    int to;

public:

    Connection(int f, int t) {
        from = f;
        to = t;
    }

    int getFrom() const {
        return from;
    }

    int getTo() const {
        return to;
    }
};

// =====================================
// Network Management Class
// =====================================

class Network {

private:

    vector<unique_ptr<Device>> devices;
    vector<Connection> connections;

public:

    // Function Overloading 1
    void addDevice(unique_ptr<Device> d) {
        devices.push_back(move(d));
    }

    // Function Overloading 2
    void addDevice(int id, string name, string type) {

        if (type == "Router") {
            addDevice(unique_ptr<Device>(
                new Router(id, name)));
        }
        else if (type == "Server") {
            addDevice(unique_ptr<Device>(
                new Server(id, name)));
        }
        else {
            addDevice(unique_ptr<Device>(
                new Computer(id, name)));
        }
    }

    // Add Connection 1
    void addConnection(int from, int to) {
        connections.push_back(Connection(from, to));
    }

    // Add Connection 2
    void addConnection(Connection c) {
        connections.push_back(c);
    }

    // Find Device
    int findDevice(int id) const {

        for (int i = 0; i < devices.size(); i++) {

            if (devices[i]->getId() == id) {
                return i;
            }
        }

        return -1;
    }

    // Display Devices
    void showDevices() const {

        for (const auto& d : devices) {
            d->displayInfo();
        }
    }

    // Simulate Failure
    void failDevice(int id) {

        int index = findDevice(id);

        if (index != -1) {

            devices[index]->fail();

            cout << "Device "
                 << id << " failed!" << endl;
        }
        else {
            cout << "Device Not Found!" << endl;
        }
    }

    // Restore Device
    void restoreDevice(int id) {

        int index = findDevice(id);

        if (index != -1) {

            devices[index]->restore();

            cout << "Device "
                 << id << " restored!" << endl;
        }
        else {
            cout << "Device Not Found!" << endl;
        }
    }

    // BFS Algorithm
    void BFS() {

        int start = -1;

        // Find first active device
        for (int i = 0; i < devices.size(); i++) {

            if (devices[i]->isActive()) {
                start = i;
                break;
            }
        }

        if (start == -1) {
            cout << "No Active Devices!" << endl;
            return;
        }

        vector<bool> visited(devices.size(), false);

        queue<int> q;

        visited[start] = true;
        q.push(start);

        cout << "Connected Devices: ";

        while (!q.empty()) {

            int current = q.front();
            q.pop();

            cout << devices[current]->getId() << " ";

            for (int i = 0; i < connections.size(); i++) {

                int nextID = -1;

                if (connections[i].getFrom() ==
                    devices[current]->getId()) {

                    nextID = connections[i].getTo();
                }

                else if (connections[i].getTo() ==
                         devices[current]->getId()) {

                    nextID = connections[i].getFrom();
                }

                int next = findDevice(nextID);

                if (next != -1 &&
                    devices[next]->isActive() &&
                    !visited[next]) {

                    visited[next] = true;
                    q.push(next);
                }
            }
        }

        cout << endl;

        cout << "Disconnected Devices: ";

        for (int i = 0; i < devices.size(); i++) {

            if (devices[i]->isActive() &&
                !visited[i]) {

                cout << devices[i]->getId() << " ";
            }
        }

        cout << endl;
    }
};

// =====================================
// Main Function
// =====================================

int main() {

    Network network;

    // Create Devices
    network.addDevice(1, "Computer", "Computer");
    network.addDevice(2, "Router", "Router");
    network.addDevice(3, "Server", "Server");

    network.addDevice(
        unique_ptr<Device>(new Router(4, "Router 2")));

    network.addDevice(
        unique_ptr<Device>(new Computer(5, "Computer 2")));

    // Connect Devices
    network.addConnection(Connection(1, 2));
    network.addConnection(2, 3);
    network.addConnection(1, 4);
    network.addConnection(4, 3);
    network.addConnection(3, 5);

    cout << "\n====================================\n";
    cout << " DIGITAL NETWORK FAILURE SIMULATOR\n";
    cout << "====================================\n";

    cout << "\n1. Normal Network:\n";
    network.showDevices();

    cout << "\n2. BFS Before Failure:\n";
    network.BFS();

    // User chooses device
    int failedID;

    cout << "\nEnter Device ID to Fail (1-5): ";
    cin >> failedID;

    while (failedID < 1 || failedID > 5) {

        cout << "Invalid ID! Enter a number from 1 to 5: ";
        cin >> failedID;
    }

    // Fail selected device
    cout << "\n3. Simulating Device Failure:\n";
    network.failDevice(failedID);

    cout << "\n4. Network After Failure:\n";
    network.showDevices();

    cout << "\n5. BFS After Failure:\n";
    network.BFS();

    // Restore selected device
    cout << "\n6. Restoring Device:\n";
    network.restoreDevice(failedID);

    cout << "\n7. Network After Recovery:\n";
    network.showDevices();

    cout << "\n8. BFS After Recovery:\n";
    network.BFS();

    cout << "\n====================================\n";
    cout << " SIMULATION FINISHED\n";
    cout << "====================================\n";

    return 0;
}
