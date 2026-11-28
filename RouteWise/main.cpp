#include "Member1.h"
#include "Member2.h"
#include "Member3.h"
#include <iostream>
#include <iomanip>
#include <limits>
#include <string>

using namespace std;

string readLine(const string& prompt)
{
    string value;
    cout << prompt;
    getline(cin, value);
    return value;
}

int readInteger(const string& prompt)
{
    int value;

    while (true)
    {
        cout << prompt;

        if (cin >> value)
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Please enter a valid integer.\n";
    }
}

double readDecimal(const string& prompt)
{
    double value;

    while (true)
    {
        cout << prompt;

        if (cin >> value)
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Please enter a valid number.\n";
    }
}

void showParcelDetails(Parcel* parcel, CustomerParcelManager& records)
{
    if (parcel == nullptr)
    {
        cout << "Parcel not found.\n";
        return;
    }

    Customer* customer = records.findCustomer(parcel->customerID);
    cout << "\nPARCEL DETAILS\n";
    cout << "Tracking ID : " << parcel->trackingID << "\n";
    cout << "Customer ID : " << parcel->customerID << "\n";

    if (customer != nullptr)
    {
        cout << "Customer    : " << customer->name << "\n";
        cout << "Phone       : " << customer->phone << "\n";
    }

    cout << "Source      : " << parcel->source << "\n";
    cout << "Destination : " << parcel->destination << "\n";
    cout << "Weight      : " << fixed << setprecision(2) << parcel->weight << " kg\n";
    cout << "Priority    : " << parcel->priority << "/10\n";
    cout << "Status      : " << parcel->status << "\n";
}

void loadDemonstrationData(CustomerParcelManager& records, DispatchManager& dispatch, ParcelTreeIndex& trees, CityGraph& graph)
{
    graph.addLocation("Warehouse");
    graph.addLocation("City Center");
    graph.addLocation("University");
    graph.addLocation("Hospital");
    graph.addLocation("Airport");
    graph.addLocation("Railway Station");
    graph.addLocation("Industrial Area");
    graph.addLocation("Residential Area");

    graph.addRoad("Warehouse", "City Center", 4);
    graph.addRoad("Warehouse", "Industrial Area", 6);
    graph.addRoad("City Center", "University", 3);
    graph.addRoad("City Center", "Hospital", 5);
    graph.addRoad("City Center", "Railway Station", 4);
    graph.addRoad("University", "Airport", 7);
    graph.addRoad("Hospital", "Residential Area", 3);
    graph.addRoad("Railway Station", "Airport", 6);
    graph.addRoad("Industrial Area", "Residential Area", 5);
    graph.addRoad("Residential Area", "Airport", 8);

    records.registerCustomer(1001, "Ali Raza", "03001234567", "People Colony");
    records.registerCustomer(1002, "Sara Ahmed", "03011234567", "D Ground");
    records.registerCustomer(1003, "Hamza Malik", "03021234567", "Canal Road");
    records.registerCustomer(1004, "Ayesha Noor", "03031234567", "Susan Road");

    Parcel* parcel = records.registerParcel("RW1001", 1001, "Warehouse", "Airport", 2.5, 3);

    if (parcel != nullptr)
    {
        trees.insert(parcel);
        dispatch.addNormal(parcel, records);
    }

    parcel = records.registerParcel("RW1002", 1002, "Warehouse", "Hospital", 1.2, 9);

    if (parcel != nullptr)
    {
        trees.insert(parcel);
        dispatch.addUrgent(parcel, records);
    }

    parcel = records.registerParcel("RW1003", 1003, "City Center", "University", 5.0, 5);

    if (parcel != nullptr)
    {
        trees.insert(parcel);
        dispatch.addUrgent(parcel, records);
    }

    parcel = records.registerParcel("RW1004", 1004, "Warehouse", "Industrial Area", 7.4, 6);

    if (parcel != nullptr)
    {
        trees.insert(parcel);
        dispatch.addNormal(parcel, records);
    }

    parcel = records.registerParcel("RW1005", 1001, "University", "Airport", 0.8, 7);

    if (parcel != nullptr)
    {
        trees.insert(parcel);
        dispatch.addUrgent(parcel, records);
    }

    parcel = records.registerParcel("RW1006", 1002, "City Center", "Residential Area", 3.2, 2);

    if (parcel != nullptr)
    {
        trees.insert(parcel);
        dispatch.addNormal(parcel, records);
    }

    parcel = records.registerParcel("RW1007", 1003, "Warehouse", "Railway Station", 4.1, 10);

    if (parcel != nullptr)
    {
        trees.insert(parcel);
        dispatch.addUrgent(parcel, records);
    }

    parcel = records.registerParcel("RW1008", 1004, "Hospital", "Airport", 2.0, 4);

    if (parcel != nullptr)
    {
        trees.insert(parcel);
        dispatch.addNormal(parcel, records);
    }

    records.discardUndoHistory();
}

void displayMenu()
{
    cout << "\n====================================================\n";
    cout << "             ROUTEWISE DELIVERY SYSTEM\n";
    cout << "====================================================\n";
    cout << " 1. Register Customer\n";
    cout << " 2. Register Parcel\n";
    cout << " 3. Search Parcel by Tracking ID\n";
    cout << " 4. Add Normal Delivery Request\n";
    cout << " 5. Add Urgent Delivery Request\n";
    cout << " 6. Process Next Delivery\n";
    cout << " 7. Mark Parcel as Delivered\n";
    cout << " 8. Undo Last Operation\n";
    cout << " 9. Display Pending Deliveries\n";
    cout << "10. Display Customer Records\n";
    cout << "11. Display Parcel Records\n";
    cout << "12. Display BST and AVL Traversals\n";
    cout << "13. Add City Location\n";
    cout << "14. Add Road\n";
    cout << "15. Display City Network\n";
    cout << "16. BFS Network Traversal\n";
    cout << "17. DFS Network Traversal\n";
    cout << "18. Find Shortest Delivery Route\n";
    cout << "19. Generate Minimum Delivery Network\n";
    cout << "20. Compare BST and AVL Performance\n";
    cout << "21. Display Delivery History\n";
    cout << "22. Display System Statistics\n";
    cout << "23. Exit\n";
    cout << "====================================================\n";
}

int main()
{
    CustomerParcelManager records;
    DispatchManager dispatch;
    ParcelTreeIndex trees;
    CityGraph graph;

    loadDemonstrationData(records, dispatch, trees, graph);

    cout << "RouteWise demonstration data loaded successfully.\n";
    cout << "You can use the existing records or add your own test data.\n";

    bool running = true;

    while (running)
    {
        displayMenu();
        int choice = readInteger("Enter your choice: ");

        if (choice == 1)
        {
            int customerID = readInteger("Enter customer ID: ");
            string name = readLine("Enter customer name: ");
            string phone = readLine("Enter phone number: ");
            string address = readLine("Enter address: ");

            if (records.registerCustomer(customerID, name, phone, address))
            {
                cout << "Customer registered successfully.\n";
            }
            else
            {
                cout << "Customer could not be registered. Check the ID and required fields.\n";
            }
        }
        else if (choice == 2)
        {
            string trackingID = readLine("Enter tracking ID: ");
            int customerID = readInteger("Enter customer ID: ");
            string source = readLine("Enter parcel source: ");
            string destination = readLine("Enter parcel destination: ");
            double weight = readDecimal("Enter parcel weight in kg: ");
            int priority = readInteger("Enter priority (1 to 10): ");
            Parcel* parcel = records.registerParcel(trackingID, customerID, source, destination, weight, priority);

            if (parcel != nullptr)
            {
                trees.insert(parcel);
                cout << "Parcel registered and indexed in the hash table, BST, and AVL tree.\n";
            }
            else
            {
                cout << "Parcel registration failed. Ensure the customer exists, tracking ID is unique, weight is positive, and priority is between 1 and 10.\n";
            }
        }
        else if (choice == 3)
        {
            string trackingID = readLine("Enter tracking ID to search: ");
            Parcel* parcel = records.findParcel(trackingID);

            if (parcel != nullptr)
            {
                showParcelDetails(parcel, records);
                cout << "Hash table lookup: Found\n";
                cout << "BST lookup: " << (trees.searchBST(trackingID) != nullptr ? "Found" : "Not found") << "\n";
                cout << "AVL lookup: " << (trees.searchAVL(trackingID) != nullptr ? "Found" : "Not found") << "\n";
            }
            else
            {
                cout << "No parcel exists with tracking ID " << trackingID << ".\n";
            }
        }
        else if (choice == 4)
        {
            string trackingID = readLine("Enter tracking ID for normal delivery: ");
            Parcel* parcel = records.findParcel(trackingID);

            if (dispatch.addNormal(parcel, records))
            {
                cout << "Normal delivery request added to the queue.\n";
            }
            else
            {
                cout << "Request failed. Check the tracking ID and ensure the parcel is still Registered.\n";
            }
        }
        else if (choice == 5)
        {
            string trackingID = readLine("Enter tracking ID for urgent delivery: ");
            Parcel* parcel = records.findParcel(trackingID);

            if (dispatch.addUrgent(parcel, records))
            {
                cout << "Urgent delivery request added to the priority heap.\n";
            }
            else
            {
                cout << "Request failed. Check the tracking ID and ensure the parcel is still Registered.\n";
            }
        }
        else if (choice == 6)
        {
            if (!dispatch.processNext(records))
            {
                cout << "There are no pending delivery requests.\n";
            }
        }
        else if (choice == 7)
        {
            string trackingID = readLine("Enter tracking ID to mark as delivered: ");
            Parcel* parcel = records.findParcel(trackingID);

            if (parcel == nullptr)
            {
                cout << "Parcel not found.\n";
            }
            else if (parcel->status != "In Transit")
            {
                cout << "Only a parcel with In Transit status can be marked as Delivered. Current status: " << parcel->status << "\n";
            }
            else
            {
                records.recordStatusChange(parcel, "Delivered", UNDO_STATUS_ONLY, false, 0, "Parcel marked as delivered");
                cout << "Parcel marked as Delivered.\n";
            }
        }
        else if (choice == 8)
        {
            if (records.undoLast(dispatch))
            {
                cout << "The most recent status-changing operation has been undone.\n";
            }
            else
            {
                cout << "There is no undo operation available, or the pending request could not be restored.\n";
            }
        }
        else if (choice == 9)
        {
            dispatch.displayPending();
        }
        else if (choice == 10)
        {
            records.displayCustomers();
        }
        else if (choice == 11)
        {
            records.displayParcels();
        }
        else if (choice == 12)
        {
            trees.displayTraversals();
        }
        else if (choice == 13)
        {
            string cityName = readLine("Enter new city/location name: ");

            if (graph.addLocation(cityName))
            {
                cout << "Location added successfully.\n";
            }
            else
            {
                cout << "Location could not be added. The name may be empty or already exist.\n";
            }
        }
        else if (choice == 14)
        {
            string firstCity = readLine("Enter first location: ");
            string secondCity = readLine("Enter second location: ");
            int distance = readInteger("Enter road distance in km: ");

            if (graph.addRoad(firstCity, secondCity, distance))
            {
                cout << "Road added or updated successfully.\n";
            }
            else
            {
                cout << "Road could not be added. Both locations must exist and distance must be positive.\n";
            }
        }
        else if (choice == 15)
        {
            graph.displayNetwork();
        }
        else if (choice == 16)
        {
            string startCity = readLine("Enter BFS starting location: ");
            string destinationCity = readLine("Enter destination to check: ");
            graph.breadthFirstSearch(startCity, destinationCity);
        }
        else if (choice == 17)
        {
            string startCity = readLine("Enter DFS starting location: ");
            string destinationCity = readLine("Enter destination to check: ");
            graph.depthFirstSearch(startCity, destinationCity);
        }
        else if (choice == 18)
        {
            string sourceCity = readLine("Enter route source: ");
            string destinationCity = readLine("Enter route destination: ");
            graph.shortestRoute(sourceCity, destinationCity);
        }
        else if (choice == 19)
        {
            graph.minimumSpanningNetwork();
        }
        else if (choice == 20)
        {
            trees.comparePerformance();
        }
        else if (choice == 21)
        {
            records.displayHistory();
        }
        else if (choice == 22)
        {
            cout << "\nSYSTEM STATISTICS\n";
            cout << "Registered customers       : " << records.getCustomerCount() << "\n";
            cout << "Registered parcels         : " << records.getParcelCount() << "\n";
            cout << "Pending normal deliveries  : " << dispatch.getNormalCount() << "\n";
            cout << "Pending urgent deliveries  : " << dispatch.getUrgentCount() << "\n";
            cout << "City locations             : " << graph.getLocationCount() << "\n";
            cout << "Road connections           : " << graph.getRoadCount() << "\n";
            cout << "History operations         : " << records.getHistoryCount() << "\n";
            cout << "BST height                 : " << trees.getBSTHeight() << "\n";
            cout << "AVL height                 : " << trees.getAVLHeight() << "\n";
        }
        else if (choice == 23)
        {
            running = false;
            cout << "RouteWise closed. Thank you.\n";
        }
        else
        {
            cout << "Invalid menu choice. Select a number from 1 to 23.\n";
        }
    }

    return 0;
}
