#include "Member1.h"
#include "Member2.h"
#include <iostream>
#include <iomanip>

using namespace std;

CustomerParcelManager::CustomerParcelManager()
{
    customerHead = nullptr;
    parcelHead = nullptr;
    customerCount = 0;
    parcelCount = 0;
    hashCapacity = 17;
    hashCount = 0;
    hashTable = new Parcel * [hashCapacity];

    for (int i = 0; i < hashCapacity; i++)
    {
        hashTable[i] = nullptr;
    }

    undoTop = nullptr;
    historyHead = nullptr;
    historyTail = nullptr;
    historyCount = 0;
}

CustomerParcelManager::~CustomerParcelManager()
{
    clearUndoStack();

    while (historyHead != nullptr)
    {
        HistoryNode* current = historyHead;
        historyHead = historyHead->next;
        delete current;
    }

    while (customerHead != nullptr)
    {
        Customer* current = customerHead;
        customerHead = customerHead->next;
        delete current;
    }

    while (parcelHead != nullptr)
    {
        Parcel* current = parcelHead;
        parcelHead = parcelHead->next;
        delete current;
    }

    delete[] hashTable;
}

unsigned long long CustomerParcelManager::hashKey(const string& key) const
{
    unsigned long long value = 5381;

    for (unsigned long long i = 0; i < key.length(); i++)
    {
        value = (value * 33) + static_cast<unsigned char>(key[i]);
    }

    return value;
}

void CustomerParcelManager::resizeHash()
{
    int oldCapacity = hashCapacity;
    Parcel** oldTable = hashTable;
    hashCapacity = (hashCapacity * 2) + 1;
    hashTable = new Parcel * [hashCapacity];

    for (int i = 0; i < hashCapacity; i++)
    {
        hashTable[i] = nullptr;
    }

    hashCount = 0;

    for (int i = 0; i < oldCapacity; i++)
    {
        if (oldTable[i] != nullptr)
        {
            insertIntoHash(oldTable[i]);
        }
    }

    delete[] oldTable;
}

bool CustomerParcelManager::insertIntoHash(Parcel* parcel)
{
    if (parcel == nullptr)
    {
        return false;
    }

    unsigned long long index = hashKey(parcel->trackingID) % hashCapacity;

    for (int attempt = 0; attempt < hashCapacity; attempt++)
    {
        int position = static_cast<int>((index + attempt) % hashCapacity);

        if (hashTable[position] == nullptr)
        {
            hashTable[position] = parcel;
            hashCount++;
            return true;
        }

        if (hashTable[position]->trackingID == parcel->trackingID)
        {
            return false;
        }
    }

    return false;
}

bool CustomerParcelManager::registerCustomer(int customerID, const string& name, const string& phone, const string& address)
{
    if (customerID <= 0 || name.empty() || phone.empty() || address.empty() || findCustomer(customerID) != nullptr)
    {
        return false;
    }

    Customer* customer = new Customer;
    customer->customerID = customerID;
    customer->name = name;
    customer->phone = phone;
    customer->address = address;
    customer->next = nullptr;

    if (customerHead == nullptr)
    {
        customerHead = customer;
    }
    else
    {
        Customer* current = customerHead;

        while (current->next != nullptr)
        {
            current = current->next;
        }

        current->next = customer;
    }

    customerCount++;
    return true;
}

Parcel* CustomerParcelManager::registerParcel(const string& trackingID, int customerID, const string& source, const string& destination, double weight, int priority)
{
    if (trackingID.empty() || source.empty() || destination.empty() || weight <= 0.0 || priority < 1 || priority > 10)
    {
        return nullptr;
    }

    if (findCustomer(customerID) == nullptr || findParcel(trackingID) != nullptr)
    {
        return nullptr;
    }

    if ((hashCount + 1) * 100 >= hashCapacity * 70)
    {
        resizeHash();
    }

    Parcel* parcel = new Parcel;
    parcel->trackingID = trackingID;
    parcel->customerID = customerID;
    parcel->source = source;
    parcel->destination = destination;
    parcel->weight = weight;
    parcel->priority = priority;
    parcel->status = "Registered";
    parcel->next = nullptr;

    if (!insertIntoHash(parcel))
    {
        delete parcel;
        return nullptr;
    }

    if (parcelHead == nullptr)
    {
        parcelHead = parcel;
    }
    else
    {
        Parcel* current = parcelHead;

        while (current->next != nullptr)
        {
            current = current->next;
        }

        current->next = parcel;
    }

    parcelCount++;
    return parcel;
}

Customer* CustomerParcelManager::findCustomer(int customerID) const
{
    Customer* current = customerHead;

    while (current != nullptr)
    {
        if (current->customerID == customerID)
        {
            return current;
        }

        current = current->next;
    }

    return nullptr;
}

Parcel* CustomerParcelManager::findParcel(const string& trackingID) const
{
    if (hashCapacity <= 0)
    {
        return nullptr;
    }

    unsigned long long index = hashKey(trackingID) % hashCapacity;

    for (int attempt = 0; attempt < hashCapacity; attempt++)
    {
        int position = static_cast<int>((index + attempt) % hashCapacity);

        if (hashTable[position] == nullptr)
        {
            return nullptr;
        }

        if (hashTable[position]->trackingID == trackingID)
        {
            return hashTable[position];
        }
    }

    return nullptr;
}

void CustomerParcelManager::appendHistory(const string& trackingID, const string& previousStatus, const string& newStatus, const string& action)
{
    HistoryNode* node = new HistoryNode;
    node->trackingID = trackingID;
    node->previousStatus = previousStatus;
    node->newStatus = newStatus;
    node->action = action;
    node->next = nullptr;

    if (historyHead == nullptr)
    {
        historyHead = node;
        historyTail = node;
    }
    else
    {
        historyTail->next = node;
        historyTail = node;
    }

    historyCount++;
}

bool CustomerParcelManager::recordStatusChange(Parcel* parcel, const string& newStatus, UndoKind kind, bool urgent, unsigned long long sequence, const string& action)
{
    if (parcel == nullptr || newStatus.empty())
    {
        return false;
    }

    UndoRecord* record = new UndoRecord;
    record->parcel = parcel;
    record->previousStatus = parcel->status;
    record->newStatus = newStatus;
    record->kind = kind;
    record->urgent = urgent;
    record->sequence = sequence;
    record->next = undoTop;
    undoTop = record;

    appendHistory(parcel->trackingID, parcel->status, newStatus, action);
    parcel->status = newStatus;
    return true;
}

bool CustomerParcelManager::undoLast(DispatchManager& dispatch)
{
    if (undoTop == nullptr)
    {
        return false;
    }

    UndoRecord* record = undoTop;

    if (record->kind == UNDO_REMOVE_PENDING)
    {
        if (!dispatch.removePending(record->parcel, record->urgent))
        {
            return false;
        }
    }
    else if (record->kind == UNDO_RESTORE_PENDING)
    {
        if (!dispatch.restorePending(record->parcel, record->urgent, record->sequence))
        {
            return false;
        }
    }

    string currentStatus = record->parcel->status;
    record->parcel->status = record->previousStatus;
    appendHistory(record->parcel->trackingID, currentStatus, record->previousStatus, "Undo last operation");
    undoTop = record->next;
    delete record;
    return true;
}

void CustomerParcelManager::clearUndoStack()
{
    while (undoTop != nullptr)
    {
        UndoRecord* current = undoTop;
        undoTop = undoTop->next;
        delete current;
    }
}

void CustomerParcelManager::discardUndoHistory()
{
    clearUndoStack();
}

void CustomerParcelManager::displayCustomers() const
{
    cout << "\nCUSTOMER RECORDS\n";
    cout << left << setw(12) << "Customer ID" << setw(24) << "Name" << setw(18) << "Phone" << "Address\n";
    cout << string(78, '-') << "\n";

    Customer* current = customerHead;

    while (current != nullptr)
    {
        cout << left << setw(12) << current->customerID << setw(24) << current->name << setw(18) << current->phone << current->address << "\n";
        current = current->next;
    }

    if (customerHead == nullptr)
    {
        cout << "No customers registered.\n";
    }
}

void CustomerParcelManager::displayParcels() const
{
    cout << "\nPARCEL RECORDS\n";
    cout << left << setw(14) << "Tracking ID" << setw(12) << "Customer" << setw(22) << "Source" << setw(22) << "Destination" << setw(10) << "Weight" << setw(10) << "Priority" << "Status\n";
    cout << string(112, '-') << "\n";

    Parcel* current = parcelHead;

    while (current != nullptr)
    {
        cout << left << setw(14) << current->trackingID << setw(12) << current->customerID << setw(22) << current->source << setw(22) << current->destination << setw(10) << fixed << setprecision(1) << current->weight << setw(10) << current->priority << current->status << "\n";
        current = current->next;
    }

    if (parcelHead == nullptr)
    {
        cout << "No parcels registered.\n";
    }
}

void CustomerParcelManager::displayHistory() const
{
    cout << "\nDELIVERY STATUS HISTORY\n";
    cout << left << setw(14) << "Tracking ID" << setw(24) << "Previous Status" << setw(24) << "New Status" << "Action\n";
    cout << string(100, '-') << "\n";

    HistoryNode* current = historyHead;

    while (current != nullptr)
    {
        cout << left << setw(14) << current->trackingID << setw(24) << current->previousStatus << setw(24) << current->newStatus << current->action << "\n";
        current = current->next;
    }

    if (historyHead == nullptr)
    {
        cout << "No delivery history available.\n";
    }
}

int CustomerParcelManager::getCustomerCount() const
{
    return customerCount;
}

int CustomerParcelManager::getParcelCount() const
{
    return parcelCount;
}

unsigned long long CustomerParcelManager::getHistoryCount() const
{
    return historyCount;
}
