#ifndef MEMBER2_H
#define MEMBER2_H

#include "Member1.h"

struct DeliveryRequest
{
    Parcel* parcel;
    int priority;
    unsigned long long sequence;
};

class NormalQueue
{
private:
    struct Node;
    Node* frontNode;
    Node* rearNode;
    int itemCount;

public:
    NormalQueue();
    ~NormalQueue();
    bool enqueue(Parcel* parcel, unsigned long long sequence);
    bool enqueueInSequence(Parcel* parcel, unsigned long long sequence);
    bool dequeue(DeliveryRequest& request);
    bool removeByParcel(Parcel* parcel);
    int size() const;
    void display() const;
};

class UrgentHeap
{
private:
    DeliveryRequest* items;
    int itemCount;
    int capacity;

    bool hasHigherPriority(const DeliveryRequest& first, const DeliveryRequest& second) const;
    void resize();
    void siftUp(int index);
    void siftDown(int index);

public:
    UrgentHeap();
    ~UrgentHeap();
    bool push(Parcel* parcel, unsigned long long sequence);
    bool pop(DeliveryRequest& request);
    bool removeByParcel(Parcel* parcel);
    int size() const;
    void displayByPriority() const;
};

class DispatchManager
{
private:
    NormalQueue normalQueue;
    UrgentHeap urgentHeap;
    unsigned long long nextSequence;

public:
    DispatchManager();
    bool addNormal(Parcel* parcel, CustomerParcelManager& records);
    bool addUrgent(Parcel* parcel, CustomerParcelManager& records);
    bool processNext(CustomerParcelManager& records);
    bool removePending(Parcel* parcel, bool urgent);
    bool restorePending(Parcel* parcel, bool urgent, unsigned long long sequence);
    void displayPending() const;
    int getNormalCount() const;
    int getUrgentCount() const;
};

class ParcelTreeIndex
{
private:
    struct BSTNode;
    struct AVLNode;
    BSTNode* bstRoot;
    AVLNode* avlRoot;
    int itemCount;

    BSTNode* insertBST(BSTNode* root, Parcel* parcel);
    AVLNode* insertAVL(AVLNode* root, Parcel* parcel);
    AVLNode* rotateRight(AVLNode* root);
    AVLNode* rotateLeft(AVLNode* root);
    int avlHeight(AVLNode* node) const;
    int bstHeight(BSTNode* node) const;
    Parcel* searchBSTNode(BSTNode* node, const string& trackingID) const;
    Parcel* searchAVLNode(AVLNode* node, const string& trackingID) const;
    void displayBSTInOrder(BSTNode* node) const;
    void displayAVLInOrder(AVLNode* node) const;
    void destroyBST(BSTNode* node);
    void destroyAVL(AVLNode* node);

public:
    ParcelTreeIndex();
    ~ParcelTreeIndex();
    void insert(Parcel* parcel);
    Parcel* searchBST(const string& trackingID) const;
    Parcel* searchAVL(const string& trackingID) const;
    void displayTraversals() const;
    void comparePerformance() const;
    int getBSTHeight() const;
    int getAVLHeight() const;
};

#endif
#pragma once
