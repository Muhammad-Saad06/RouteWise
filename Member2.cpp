#include "Member2.h"
#include <iostream>
#include <iomanip>

using namespace std;

struct NormalQueue::Node
{
    DeliveryRequest request;
    Node* next;
};

NormalQueue::NormalQueue()
{
    frontNode = nullptr;
    rearNode = nullptr;
    itemCount = 0;
}

NormalQueue::~NormalQueue()
{
    while (frontNode != nullptr)
    {
        Node* current = frontNode;
        frontNode = frontNode->next;
        delete current;
    }

    rearNode = nullptr;
    itemCount = 0;
}

bool NormalQueue::enqueue(Parcel* parcel, unsigned long long sequence)
{
    if (parcel == nullptr)
    {
        return false;
    }

    Node* node = new Node;
    node->request.parcel = parcel;
    node->request.priority = parcel->priority;
    node->request.sequence = sequence;
    node->next = nullptr;

    if (rearNode == nullptr)
    {
        frontNode = node;
        rearNode = node;
    }
    else
    {
        rearNode->next = node;
        rearNode = node;
    }

    itemCount++;
    return true;
}

bool NormalQueue::enqueueInSequence(Parcel* parcel, unsigned long long sequence)
{
    if (parcel == nullptr)
    {
        return false;
    }

    Node* node = new Node;
    node->request.parcel = parcel;
    node->request.priority = parcel->priority;
    node->request.sequence = sequence;
    node->next = nullptr;

    if (frontNode == nullptr || sequence < frontNode->request.sequence)
    {
        node->next = frontNode;
        frontNode = node;

        if (rearNode == nullptr)
        {
            rearNode = node;
        }
    }
    else
    {
        Node* current = frontNode;

        while (current->next != nullptr && current->next->request.sequence <= sequence)
        {
            current = current->next;
        }

        node->next = current->next;
        current->next = node;

        if (node->next == nullptr)
        {
            rearNode = node;
        }
    }

    itemCount++;
    return true;
}

bool NormalQueue::dequeue(DeliveryRequest& request)
{
    if (frontNode == nullptr)
    {
        return false;
    }

    Node* current = frontNode;
    request = current->request;
    frontNode = frontNode->next;

    if (frontNode == nullptr)
    {
        rearNode = nullptr;
    }

    delete current;
    itemCount--;
    return true;
}

bool NormalQueue::removeByParcel(Parcel* parcel)
{
    if (parcel == nullptr || frontNode == nullptr)
    {
        return false;
    }

    Node* current = frontNode;
    Node* previous = nullptr;

    while (current != nullptr)
    {
        if (current->request.parcel == parcel)
        {
            if (previous == nullptr)
            {
                frontNode = current->next;
            }
            else
            {
                previous->next = current->next;
            }

            if (current == rearNode)
            {
                rearNode = previous;
            }

            delete current;
            itemCount--;
            return true;
        }

        previous = current;
        current = current->next;
    }

    return false;
}

int NormalQueue::size() const
{
    return itemCount;
}

void NormalQueue::display() const
{
    Node* current = frontNode;

    while (current != nullptr)
    {
        cout << "  " << current->request.parcel->trackingID << " | priority " << current->request.priority << " | arrival " << current->request.sequence << "\n";
        current = current->next;
    }
}

UrgentHeap::UrgentHeap()
{
    capacity = 8;
    itemCount = 0;
    items = new DeliveryRequest[capacity];
}

UrgentHeap::~UrgentHeap()
{
    delete[] items;
}

bool UrgentHeap::hasHigherPriority(const DeliveryRequest& first, const DeliveryRequest& second) const
{
    if (first.priority != second.priority)
    {
        return first.priority > second.priority;
    }

    return first.sequence < second.sequence;
}

void UrgentHeap::resize()
{
    int newCapacity = capacity * 2;
    DeliveryRequest* newItems = new DeliveryRequest[newCapacity];

    for (int i = 0; i < itemCount; i++)
    {
        newItems[i] = items[i];
    }

    delete[] items;
    items = newItems;
    capacity = newCapacity;
}

void UrgentHeap::siftUp(int index)
{
    while (index > 0)
    {
        int parent = (index - 1) / 2;

        if (hasHigherPriority(items[index], items[parent]))
        {
            DeliveryRequest temporary = items[index];
            items[index] = items[parent];
            items[parent] = temporary;
            index = parent;
        }
        else
        {
            break;
        }
    }
}

void UrgentHeap::siftDown(int index)
{
    while (true)
    {
        int left = (index * 2) + 1;
        int right = (index * 2) + 2;
        int best = index;

        if (left < itemCount && hasHigherPriority(items[left], items[best]))
        {
            best = left;
        }

        if (right < itemCount && hasHigherPriority(items[right], items[best]))
        {
            best = right;
        }

        if (best == index)
        {
            break;
        }

        DeliveryRequest temporary = items[index];
        items[index] = items[best];
        items[best] = temporary;
        index = best;
    }
}

bool UrgentHeap::push(Parcel* parcel, unsigned long long sequence)
{
    if (parcel == nullptr)
    {
        return false;
    }

    if (itemCount == capacity)
    {
        resize();
    }

    items[itemCount].parcel = parcel;
    items[itemCount].priority = parcel->priority;
    items[itemCount].sequence = sequence;
    siftUp(itemCount);
    itemCount++;
    return true;
}

bool UrgentHeap::pop(DeliveryRequest& request)
{
    if (itemCount == 0)
    {
        return false;
    }

    request = items[0];
    itemCount--;

    if (itemCount > 0)
    {
        items[0] = items[itemCount];
        siftDown(0);
    }

    return true;
}

bool UrgentHeap::removeByParcel(Parcel* parcel)
{
    if (parcel == nullptr)
    {
        return false;
    }

    int position = -1;

    for (int i = 0; i < itemCount; i++)
    {
        if (items[i].parcel == parcel)
        {
            position = i;
            break;
        }
    }

    if (position == -1)
    {
        return false;
    }

    itemCount--;

    if (position < itemCount)
    {
        items[position] = items[itemCount];
        int parent = (position - 1) / 2;

        if (position > 0 && hasHigherPriority(items[position], items[parent]))
        {
            siftUp(position);
        }
        else
        {
            siftDown(position);
        }
    }

    return true;
}

int UrgentHeap::size() const
{
    return itemCount;
}

void UrgentHeap::displayByPriority() const
{
    if (itemCount == 0)
    {
        cout << "  None\n";
        return;
    }

    DeliveryRequest* temporary = new DeliveryRequest[itemCount];

    for (int i = 0; i < itemCount; i++)
    {
        temporary[i] = items[i];
    }

    int remaining = itemCount;

    while (remaining > 0)
    {
        int best = 0;

        for (int i = 1; i < remaining; i++)
        {
            if (hasHigherPriority(temporary[i], temporary[best]))
            {
                best = i;
            }
        }

        cout << "  " << temporary[best].parcel->trackingID << " | priority " << temporary[best].priority << " | arrival " << temporary[best].sequence << "\n";
        temporary[best] = temporary[remaining - 1];
        remaining--;
    }

    delete[] temporary;
}

DispatchManager::DispatchManager()
{
    nextSequence = 1;
}

bool DispatchManager::addNormal(Parcel* parcel, CustomerParcelManager& records)
{
    if (parcel == nullptr || parcel->status != "Registered")
    {
        return false;
    }

    unsigned long long sequence = nextSequence;

    if (!normalQueue.enqueue(parcel, sequence))
    {
        return false;
    }

    nextSequence++;
    records.recordStatusChange(parcel, "Pending", UNDO_REMOVE_PENDING, false, sequence, "Normal delivery request queued");
    return true;
}

bool DispatchManager::addUrgent(Parcel* parcel, CustomerParcelManager& records)
{
    if (parcel == nullptr || parcel->status != "Registered")
    {
        return false;
    }

    unsigned long long sequence = nextSequence;

    if (!urgentHeap.push(parcel, sequence))
    {
        return false;
    }

    nextSequence++;
    records.recordStatusChange(parcel, "Pending", UNDO_REMOVE_PENDING, true, sequence, "Urgent delivery request queued");
    return true;
}

bool DispatchManager::processNext(CustomerParcelManager& records)
{
    DeliveryRequest request;
    bool processedUrgent = false;
    bool found = false;

    if (urgentHeap.size() > 0)
    {
        found = urgentHeap.pop(request);
        processedUrgent = true;
    }
    else
    {
        found = normalQueue.dequeue(request);
    }

    if (!found)
    {
        return false;
    }

    records.recordStatusChange(request.parcel, "In Transit", UNDO_RESTORE_PENDING, processedUrgent, request.sequence, "Delivery dispatched");
    cout << "Dispatched parcel " << request.parcel->trackingID;

    if (processedUrgent)
    {
        cout << " from urgent heap";
    }
    else
    {
        cout << " from normal queue";
    }

    cout << ".\n";
    return true;
}

bool DispatchManager::removePending(Parcel* parcel, bool urgent)
{
    if (urgent)
    {
        return urgentHeap.removeByParcel(parcel);
    }

    return normalQueue.removeByParcel(parcel);
}

bool DispatchManager::restorePending(Parcel* parcel, bool urgent, unsigned long long sequence)
{
    if (parcel == nullptr)
    {
        return false;
    }

    bool restored = false;

    if (urgent)
    {
        restored = urgentHeap.push(parcel, sequence);
    }
    else
    {
        restored = normalQueue.enqueueInSequence(parcel, sequence);
    }

    if (restored && sequence >= nextSequence)
    {
        nextSequence = sequence + 1;
    }

    return restored;
}

void DispatchManager::displayPending() const
{
    cout << "\nURGENT DELIVERIES (highest priority first)\n";
    urgentHeap.displayByPriority();
    cout << "\nNORMAL DELIVERIES (arrival order)\n";

    if (normalQueue.size() == 0)
    {
        cout << "  None\n";
    }
    else
    {
        normalQueue.display();
    }
}

int DispatchManager::getNormalCount() const
{
    return normalQueue.size();
}

int DispatchManager::getUrgentCount() const
{
    return urgentHeap.size();
}

struct ParcelTreeIndex::BSTNode
{
    string key;
    Parcel* parcel;
    BSTNode* left;
    BSTNode* right;
};

struct ParcelTreeIndex::AVLNode
{
    string key;
    Parcel* parcel;
    int height;
    AVLNode* left;
    AVLNode* right;
};

ParcelTreeIndex::ParcelTreeIndex()
{
    bstRoot = nullptr;
    avlRoot = nullptr;
    itemCount = 0;
}

ParcelTreeIndex::~ParcelTreeIndex()
{
    destroyBST(bstRoot);
    destroyAVL(avlRoot);
}

ParcelTreeIndex::BSTNode* ParcelTreeIndex::insertBST(BSTNode* root, Parcel* parcel)
{
    if (root == nullptr)
    {
        BSTNode* node = new BSTNode;
        node->key = parcel->trackingID;
        node->parcel = parcel;
        node->left = nullptr;
        node->right = nullptr;
        return node;
    }

    if (parcel->trackingID < root->key)
    {
        root->left = insertBST(root->left, parcel);
    }
    else if (parcel->trackingID > root->key)
    {
        root->right = insertBST(root->right, parcel);
    }

    return root;
}

int ParcelTreeIndex::avlHeight(AVLNode* node) const
{
    if (node == nullptr)
    {
        return 0;
    }

    return node->height;
}

ParcelTreeIndex::AVLNode* ParcelTreeIndex::rotateRight(AVLNode* root)
{
    AVLNode* newRoot = root->left;
    AVLNode* movedSubtree = newRoot->right;
    newRoot->right = root;
    root->left = movedSubtree;

    int leftHeight = avlHeight(root->left);
    int rightHeight = avlHeight(root->right);
    root->height = (leftHeight > rightHeight ? leftHeight : rightHeight) + 1;

    leftHeight = avlHeight(newRoot->left);
    rightHeight = avlHeight(newRoot->right);
    newRoot->height = (leftHeight > rightHeight ? leftHeight : rightHeight) + 1;
    return newRoot;
}

ParcelTreeIndex::AVLNode* ParcelTreeIndex::rotateLeft(AVLNode* root)
{
    AVLNode* newRoot = root->right;
    AVLNode* movedSubtree = newRoot->left;
    newRoot->left = root;
    root->right = movedSubtree;

    int leftHeight = avlHeight(root->left);
    int rightHeight = avlHeight(root->right);
    root->height = (leftHeight > rightHeight ? leftHeight : rightHeight) + 1;

    leftHeight = avlHeight(newRoot->left);
    rightHeight = avlHeight(newRoot->right);
    newRoot->height = (leftHeight > rightHeight ? leftHeight : rightHeight) + 1;
    return newRoot;
}

ParcelTreeIndex::AVLNode* ParcelTreeIndex::insertAVL(AVLNode* root, Parcel* parcel)
{
    if (root == nullptr)
    {
        AVLNode* node = new AVLNode;
        node->key = parcel->trackingID;
        node->parcel = parcel;
        node->height = 1;
        node->left = nullptr;
        node->right = nullptr;
        return node;
    }

    if (parcel->trackingID < root->key)
    {
        root->left = insertAVL(root->left, parcel);
    }
    else if (parcel->trackingID > root->key)
    {
        root->right = insertAVL(root->right, parcel);
    }
    else
    {
        return root;
    }

    int leftHeight = avlHeight(root->left);
    int rightHeight = avlHeight(root->right);
    root->height = (leftHeight > rightHeight ? leftHeight : rightHeight) + 1;
    int balance = leftHeight - rightHeight;

    if (balance > 1 && parcel->trackingID < root->left->key)
    {
        return rotateRight(root);
    }

    if (balance < -1 && parcel->trackingID > root->right->key)
    {
        return rotateLeft(root);
    }

    if (balance > 1 && parcel->trackingID > root->left->key)
    {
        root->left = rotateLeft(root->left);
        return rotateRight(root);
    }

    if (balance < -1 && parcel->trackingID < root->right->key)
    {
        root->right = rotateRight(root->right);
        return rotateLeft(root);
    }

    return root;
}

void ParcelTreeIndex::insert(Parcel* parcel)
{
    if (parcel == nullptr)
    {
        return;
    }

    bstRoot = insertBST(bstRoot, parcel);
    avlRoot = insertAVL(avlRoot, parcel);
    itemCount++;
}

Parcel* ParcelTreeIndex::searchBSTNode(BSTNode* node, const string& trackingID) const
{
    if (node == nullptr)
    {
        return nullptr;
    }

    if (trackingID == node->key)
    {
        return node->parcel;
    }

    if (trackingID < node->key)
    {
        return searchBSTNode(node->left, trackingID);
    }

    return searchBSTNode(node->right, trackingID);
}

Parcel* ParcelTreeIndex::searchAVLNode(AVLNode* node, const string& trackingID) const
{
    if (node == nullptr)
    {
        return nullptr;
    }

    if (trackingID == node->key)
    {
        return node->parcel;
    }

    if (trackingID < node->key)
    {
        return searchAVLNode(node->left, trackingID);
    }

    return searchAVLNode(node->right, trackingID);
}

Parcel* ParcelTreeIndex::searchBST(const string& trackingID) const
{
    return searchBSTNode(bstRoot, trackingID);
}

Parcel* ParcelTreeIndex::searchAVL(const string& trackingID) const
{
    return searchAVLNode(avlRoot, trackingID);
}

int ParcelTreeIndex::bstHeight(BSTNode* node) const
{
    if (node == nullptr)
    {
        return 0;
    }

    int leftHeight = bstHeight(node->left);
    int rightHeight = bstHeight(node->right);
    return (leftHeight > rightHeight ? leftHeight : rightHeight) + 1;
}

void ParcelTreeIndex::displayBSTInOrder(BSTNode* node) const
{
    if (node != nullptr)
    {
        displayBSTInOrder(node->left);
        cout << "  " << node->key << "\n";
        displayBSTInOrder(node->right);
    }
}

void ParcelTreeIndex::displayAVLInOrder(AVLNode* node) const
{
    if (node != nullptr)
    {
        displayAVLInOrder(node->left);
        cout << "  " << node->key << "\n";
        displayAVLInOrder(node->right);
    }
}

void ParcelTreeIndex::displayTraversals() const
{
    cout << "\nBINARY SEARCH TREE IN-ORDER TRAVERSAL\n";
    displayBSTInOrder(bstRoot);
    cout << "BST height: " << bstHeight(bstRoot) << "\n";
    cout << "\nAVL TREE IN-ORDER TRAVERSAL\n";
    displayAVLInOrder(avlRoot);
    cout << "AVL height: " << avlHeight(avlRoot) << "\n";

    if (itemCount == 0)
    {
        cout << "No parcel index entries are available.\n";
    }
}

void ParcelTreeIndex::comparePerformance() const
{
    int unbalancedHeight = bstHeight(bstRoot);
    int balancedHeight = avlHeight(avlRoot);

    cout << "\nBST AND AVL HEIGHT COMPARISON\n";
    cout << "Parcel records indexed: " << itemCount << "\n";
    cout << "BST height: " << unbalancedHeight << "\n";
    cout << "AVL height: " << balancedHeight << "\n";

    if (unbalancedHeight > balancedHeight)
    {
        cout << "The AVL tree is shorter by " << (unbalancedHeight - balancedHeight) << " level(s) for the current insertion order.\n";
    }
    else if (unbalancedHeight == balancedHeight)
    {
        cout << "Both trees currently have the same height for this insertion order.\n";
    }
    else
    {
        cout << "The AVL height is not greater than the BST height for this insertion order.\n";
    }

    cout << "A BST can become skewed when keys arrive in sorted order. The AVL tree performs rotations to maintain balance.\n";
}

int ParcelTreeIndex::getBSTHeight() const
{
    return bstHeight(bstRoot);
}

int ParcelTreeIndex::getAVLHeight() const
{
    return avlHeight(avlRoot);
}

void ParcelTreeIndex::destroyBST(BSTNode* node)
{
    if (node != nullptr)
    {
        destroyBST(node->left);
        destroyBST(node->right);
        delete node;
    }
}

void ParcelTreeIndex::destroyAVL(AVLNode* node)
{
    if (node != nullptr)
    {
        destroyAVL(node->left);
        destroyAVL(node->right);
        delete node;
    }
}
