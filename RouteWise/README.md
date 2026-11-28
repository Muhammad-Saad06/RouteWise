# RouteWise - Smart Delivery and Route Optimization System

## Project overview

RouteWise is a console-based C++ courier management application for registering customers and parcels, scheduling normal and urgent deliveries, tracking parcel statuses, undoing the most recent status-changing operation, and planning delivery routes across a weighted city network.

The application is implemented with custom data structures. It does not use STL containers such as `vector`, `list`, `queue`, `stack`, `map`, or `priority_queue`. The source code uses `new` and `delete` for dynamic memory management and includes destructors for the dynamically allocated structures.

---

## Team Members & Module Division

The codebase is modularized into three independent parts, integrated together via `main.cpp`.

| Member | Name | Roll Number | Assigned Module & Files |
| :--- | :--- | :--- | :--- |
| **Member 1** | **Muhammad Saad** | `25F-0511` | Customer, Parcel, Hashing, History, and Undo (`Member1.h`, `Member1.cpp`) |
| **Member 2** | **Ammar Ahmad** | `25F-0649` | Dispatching Queue/Heap, BST, and AVL Tree (`Member2.h`, `Member2.cpp`) |
| **Member 3** | **Muhammad Asad** | `25F-0708` | City Graph and Route Algorithms (`Member3.h`, `Member3.cpp`) |

### Part 1 - Customer, Parcel, Hashing, History, and Undo (`Member1.h`, `Member1.cpp`)
* **Developed by:** Muhammad Saad (`25F-0511`)
* Maintain customers and parcels using dynamically allocated singly linked records.
* Register customers and parcels and validate unique IDs.
* Implement a hash table with linear probing for average constant-time tracking-ID lookup, resizing automatically when the load factor reaches the threshold.
* Maintain a linked delivery-status history and a custom linked stack of undo records.
* Undo request creation or dispatch by restoring the parcel's previous status and original queue/heap position.

### Part 2 - Dispatching, BST, and AVL Tree (`Member2.h`, `Member2.cpp`)
* **Developed by:** Ammar Ahmad (`25F-0649`)
* Implement the normal-delivery FIFO queue using linked nodes and the urgent-delivery binary heap using a dynamically resized array.
* Dispatch urgent deliveries before normal deliveries (higher priority first, tie-broken by earlier arrival sequence).
* Preserve arrival sequence when undo restores a pending request.
* Maintain a standard Binary Search Tree (BST) and a self-balancing AVL tree indexed by tracking ID, supporting search, in-order traversal, and height comparison.

### Part 3 - City Graph and Route Algorithms (`Member3.h`, `Member3.cpp`)
* **Developed by:** Muhammad Asad (`25F-0708`)
* Store city locations as graph vertices and weighted undirected roads using both a linked adjacency list and a dynamically allocated adjacency matrix.
* Implement Breadth-First Search (BFS) using a custom array-based queue and Depth-First Search (DFS) using a custom array-based stack.
* Implement Dijkstra's shortest-path algorithm and Prim's minimum-spanning-tree (MST) algorithm using the adjacency matrix.

### Integration (`main.cpp`)
* Loads the demonstration dataset at startup, presents the interactive console menu, handles user input, and coordinates operations across all three modules.

---

## How to Build and Run (Visual Studio)

1. Open the solution file (`RouteWise.sln`) or project folder in **Microsoft Visual Studio**.
2. Ensure all source files (`main.cpp`, `Member1.cpp`, `Member2.cpp`, `Member3.cpp`) and headers (`Member1.h`, `Member2.h`, `Member3.h`) are included in the project.
3. Press **`Ctrl + F5`** (or select **Debug > Start Without Debugging**) to build and run the application.

---

## Data Structures & Purpose

| Data structure | RouteWise use |
| :--- | :--- |
| Singly linked list | Customer records, parcel records, adjacency lists, delivery history |
| Linked stack | Undo the most recent status-changing operation |
| Linked queue | Normal delivery dispatch |
| Binary heap | Urgent delivery priority scheduling |
| Hash table (linear probing) | Average $O(1)$ parcel lookup by tracking ID |
| Binary Search Tree (BST) | Ordered parcel index |
| AVL tree | Self-balancing parcel index |
| Graph adjacency list | Road-network representation and BFS/DFS traversal |
| Graph adjacency matrix | Weighted-edge lookup for shortest path and MST |
| Array-based queue & stack | BFS and DFS graph traversals |

---

## Main Application Features

1. Register customers and parcels (with tracking ID, customer ID, source, destination, weight, and priority).
2. Search parcels via the hash table and cross-check both BST and AVL tree indexes.
3. Schedule normal (FIFO queue) and urgent (priority heap) delivery requests.
4. Dispatch urgent requests ahead of normal requests and mark in-transit parcels as delivered.
5. Undo the latest status-changing operation, restoring previous status and queue/heap position.
6. Display pending deliveries, customer/parcel records, and BST/AVL in-order traversals.
7. Add city locations and weighted roads dynamically, and view adjacency list/matrix representations.
8. Run BFS and DFS reachability checks, Dijkstra's shortest path, and Prim's minimum spanning network.
9. Compare BST and AVL tree heights and view delivery history and system statistics.

---

## Suggested Demonstration Sequence

1. Select `9` to inspect pending deliveries (urgent heap in priority order, normal queue in arrival order).
2. Select `6` to dispatch the highest-priority urgent request.
3. Select `8` to undo the dispatch and verify the parcel returns to its original position and status.
4. Select `3` and search for `RW1007` to verify hash lookup and tree indexing.
5. Select `20` to compare tree heights (sample IDs are inserted in ascending order, demonstrating BST skew vs. AVL balance).
6. Select `16` or `17` with `Warehouse` as source and `Airport` as destination for BFS/DFS traversal.
7. Select `18` with the same endpoints to compute the shortest route via Dijkstra's algorithm.
8. Select `19` to generate the minimum spanning network via Prim's algorithm.
9. Select `15` to inspect the adjacency list and adjacency matrix.

---

## Time-Complexity Summary

Let $n$ be the number of parcels/customers, $V$ the number of graph vertices, and $E$ the number of graph edges.

| Operation | Time complexity | Notes |
| :--- | :---: | :--- |
| Customer / Parcel registration | $O(n)$ | Singly linked list append and duplicate validation |
| Hash lookup | $O(1)$ avg, $O(n)$ worst | Linear probing with automatic load-factor rehashing |
| Normal queue enqueue / dequeue | $O(1)$ | Linked queue with front and rear pointers |
| Urgent heap insert / extract-max | $O(\log n)$ | Binary heap operations |
| BST search / insertion | $O(\log n)$ avg, $O(n)$ worst | Sorted input skews an unbalanced BST |
| AVL search / insertion | $O(\log n)$ | Rotations guarantee logarithmic height |
| BFS and DFS | $O(V + E)$ | Uses the adjacency-list representation |
| Dijkstra & Prim | $O(V^2)$ | Uses the adjacency matrix with linear vertex selection |

---

## Memory Management & Implementation Notes

* **Dynamic Allocation:** All records, hash buckets, tree nodes, heap arrays, and graph structures are allocated via `new` and cleaned up properly in class destructors using `delete` / `delete[]`. Non-owning pointers (such as tree pointers to parcel objects) are never double-deleted.
* **Validation Rules:** Priority values range from `1` to `10` (higher = more urgent). Road distances must be positive integers, and roads are undirected.
* **State Transitions:** A parcel can only be queued when `Registered`, and marked `Delivered` only when `In Transit`.