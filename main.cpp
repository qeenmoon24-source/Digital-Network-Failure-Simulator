#include <iostream>
#include <vector>
#include <queue>
#include <string>

using namespace std;

// ==============================
// Device Class
// ==============================
class Device {

private:
    int id;
    string name;
    bool active;

public:

    // Constructor
    Device(int i, string n) {
        id = i;
        name = n;
        active = true;
    }

    // Get device ID
    int getId() {
        return id;
    }

    // Get device name
    string getName() {
        return name;
    }

    // Check device status
    bool isActive() {
        return active;
    }

    // Simulate device failure
    void fail() {
        active = false;
    }

    // Restore device
    void restore() {
        active = true;
    }
};

// ==============================
// Connection Class
// ==============================
class Connection {

private:
    int from;
    int to;

public:

    Connection(int f, int t) {
        from = f;
        to = t;
    }

    int getFrom() {
        return from;
    }

    int getTo() {
        return to;
    }
};

// ==============================
// Network Class
// ==============================
class Network {

private:
    vector<Device> devices;
    vector<Connection> connections;

public:

    // Add new device
    void addDevice(Device d) {
        devices.push_back(d);
    }

    // Add connection
    void addConnection(int from, int to) {
        connections.push_back(Connection(from, to));
    }

    // Find device by ID
    int findDevice(int id) {
        for (int i = 0; i < devices.size(); i++) {
            if (devices[i].getId() == id) {
                return i;
            }
        }
        return -1;
    }

    // Display devices
    void showDevices() {
        for (int i = 0; i < devices.size(); i++) {

            cout << devices[i].getId() << " - "
                 << devices[i].getName() << " : ";

            if (devices[i].isActive())
                cout << "Active";
            else
                cout << "Failed";

            cout << endl;
        }
    }

    // Simulate failure
    void failDevice(int id) {
        int index = findDevice(id);

        if (index != -1) {
            devices[index].fail();
            cout << "Device " << id << " failed!" << endl;
        }
        else {
            cout << "Device not found!" << endl;
        }
    }

    // Restore device
    void restoreDevice(int id) {
        int index = findDevice(id);

        if (index != -1) {
            devices[index].restore();
            cout << "Device " << id << " restored!" << endl;
        }
        else {
            cout << "Device not found!" << endl;
        }
    }

    // BFS Algorithm
    void BFS(int startID) {

        int start = findDevice(startID);

        if (start == -1 || !devices[start].isActive()) {
            cout << "Invalid starting device!" << endl;
            return;
        }

        vector<bool> visited(devices.size(), false);
        queue<int> q;

        visited[start] = true;
        q.push(start);

        cout << "Connected devices: ";

        while (!q.empty()) {

            int current = q.front();
            q.pop();

            cout << devices[current].getId() << " ";

            for (int i = 0; i < connections.size(); i++) {

                int nextID = -1;

                if (connections[i].getFrom() ==
                    devices[current].getId()) {

                    nextID = connections[i].getTo();
                }
                else if (connections[i].getTo() ==
                         devices[current].getId()) {

                    nextID = connections[i].getFrom();
                }

                int next = findDevice(nextID);

                if (next != -1 &&
                    devices[next].isActive() &&
                    !visited[next]) {

                    visited[next] = true;
                    q.push(next);
                }
            }
        }

        cout << endl;

        cout << "Disconnected devices: ";

        for (int i = 0; i < devices.size(); i++) {

            if (devices[i].isActive() && !visited[i]) {
                cout << devices[i].getId() << " ";
            }
        }

        cout << endl;
    }
};

// ==============================
// Main Function
// ==============================
int main() {

    Network network;

    // Create devices
    network.addDevice(Device(1, "Computer"));
    network.addDevice(Device(2, "Router"));
    network.addDevice(Device(3, "Server"));
    network.addDevice(Device(4, "Router 2"));
    network.addDevice(Device(5, "Computer 2"));

    // Connect devices
    network.addConnection(1, 2);
    network.addConnection(2, 3);
    network.addConnection(1, 4);
    network.addConnection(4, 3);
    network.addConnection(3, 5);

    cout << "\n===== DIGITAL NETWORK FAILURE SIMULATOR =====\n";

    cout << "\n1. Normal Network:\n";
    network.showDevices();

    cout << "\n2. BFS Before Failure:\n";
    network.BFS(1);

    cout << "\n3. Simulating Device Failure:\n";
    network.failDevice(2);

    cout << "\n4. Network After Failure:\n";
    network.showDevices();

    cout << "\n5. BFS After Failure:\n";
    network.BFS(1);

    cout << "\n6. Restoring Device:\n";
    network.restoreDevice(2);

    cout << "\n7. Network After Recovery:\n";
    network.showDevices();

    cout << "\n8. BFS After Recovery:\n";
    network.BFS(1);

    cout << "\n===== SIMULATION FINISHED =====\n";

    return 0;
}
