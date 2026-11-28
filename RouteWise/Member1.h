#ifndef MEMBER1_H
#define MEMBER1_H

#include <string>

using namespace std;

class DispatchManager;

struct Customer
{
    int customerID;
    string name;
    string phone;
    string address;
    Customer* next;
};

struct Parcel
{
    string trackingID;
    int customerID;
    string source;
    string destination;
    double weight;
    int priority;
    string status;
    Parcel* next;
};

enum UndoKind
{
    UNDO_STATUS_ONLY,
    UNDO_REMOVE_PENDING,
    UNDO_RESTORE_PENDING
};

struct UndoRecord
{
    Parcel* parcel;
    string previousStatus;
    string newStatus;
    UndoKind kind;
    bool urgent;
    unsigned long long sequence;
    UndoRecord* next;
};

struct HistoryNode
{
    string trackingID;
    string previousStatus;
    string newStatus;
    string action;
    HistoryNode* next;
};

class CustomerParcelManager
{
private:
    Customer* customerHead;
    Parcel* parcelHead;
    int customerCount;
    int parcelCount;
    Parcel** hashTable;
    int hashCapacity;
    int hashCount;
    UndoRecord* undoTop;
    HistoryNode* historyHead;
    HistoryNode* historyTail;
    unsigned long long historyCount;

    unsigned long long hashKey(const string& key) const;
    bool insertIntoHash(Parcel* parcel);
    void resizeHash();
    void appendHistory(const string& trackingID, const string& previousStatus, const string& newStatus, const string& action);
    void clearUndoStack();

public:
    CustomerParcelManager();
    ~CustomerParcelManager();

    bool registerCustomer(int customerID, const string& name, const string& phone, const string& address);
    Parcel* registerParcel(const string& trackingID, int customerID, const string& source, const string& destination, double weight, int priority);
    Customer* findCustomer(int customerID) const;
    Parcel* findParcel(const string& trackingID) const;

    bool recordStatusChange(Parcel* parcel, const string& newStatus, UndoKind kind, bool urgent, unsigned long long sequence, const string& action);
    bool undoLast(DispatchManager& dispatch);
    void discardUndoHistory();

    void displayCustomers() const;
    void displayParcels() const;
    void displayHistory() const;

    int getCustomerCount() const;
    int getParcelCount() const;
    unsigned long long getHistoryCount() const;
};

#endif
