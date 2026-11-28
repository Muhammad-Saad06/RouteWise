# RouteWise - Smart Delivery and Route Optimization System

## Project overview

RouteWise is a console-based C++ courier management application for registering customers and parcels, scheduling normal and urgent deliveries, tracking parcel statuses, undoing the most recent status-changing operation, and planning delivery routes across a weighted city network.

The application is implemented with custom data structures. It does not use STL containers such as `vector`, `list`, `queue`, `stack`, `map`, or `priority_queue`. The source code uses `new` and `delete` for dynamic memory management and includes destructors for the dynamically allocated structures.

## Team division into three implementation parts

The code is separated into three modules so that three team members can develop and explain their responsibilities independently. `main.cpp` connects the modules into the final application.

### Part 1 - Customer, Parcel, Hashing, History, and Undo

Files: `Member1.h`, `Member1.cpp`

Responsibilities:

- Maintain customers and parcels using dynamically allocated singly linked records.
- Register customers and parcels and validate unique IDs.
- Implement a hash table with linear probing for average constant-time tracking-ID lookup. The table grows when its load factor reaches the configured threshold.
- Maintain a linked delivery-status history.
- Implement a custom linked stack of undo records.
- Undo request creation by removing the request from the appropriate dispatch structure, or undo dispatch by restoring the request to its original queue/heap position.
- Restore the parcel's previous status when an operation is undone.

### Part 2 - Dispatching, BST, and AVL Tree

Files: `Member2.h`, `Member2.cpp`

Responsibilities:

- Implement the normal-delivery queue using linked nodes.
- Implement an urgent-delivery binary heap using a dynamically resized raw array.
- Dispatch urgent deliveries before normal deliveries. Larger priority values are selected first; equal priorities are resolved by earlier arrival sequence.
- Preserve arrival sequence when undo restores a pending request.
- Maintain a standard Binary Search Tree and a self-balancing AVL tree, both indexed by tracking ID.
- Provide searching, in-order traversal, and height comparison for the two trees.

### Part 3 - City Graph and Route Algorithms

Files: `Member3.h`, `Member3.cpp`

Responsibilities:

- Store city locations as graph vertices.
- Store roads using both a linked adjacency-list representation and a dynamically allocated adjacency matrix.
- Add locations and weighted undirected roads.
- Implement BFS using a custom array-based queue.
- Implement DFS using a custom array-based stack.
- Implement Dijkstra's shortest-path algorithm using the adjacency matrix.
- Implement Prim's minimum-spanning-tree algorithm. For a disconnected graph, it reports the minimum spanning forest and the number of components.

### Integration

File: `main.cpp`

The shared integration file loads the demonstration dataset, presents the application menu, accepts user input, and connects the three modules. It also updates the BST and AVL indexes whenever a parcel is registered.

## Data structures and their purpose

| Data structure | RouteWise use |
|---|---|
| Singly linked list | Customer records, parcel records, adjacency lists, delivery history |
| Stack | Undo the most recent status-changing operation |
| Queue | Normal delivery dispatch and BFS traversal |
| Binary heap | Urgent delivery scheduling |
| Hash table with linear probing | Fast parcel lookup by tracking ID |
| BST | Ordered parcel index |
| AVL tree | Balanced parcel index |
| Graph adjacency list | Road-network representation and traversal |
| Graph adjacency matrix | Weighted-edge lookup for shortest path and MST |
| Array-based stack | DFS traversal |

## Main application features

1. Register customers.
2. Register parcels with tracking ID, customer ID, source, destination, weight, and priority.
3. Search for parcels through the hash table and cross-check both tree indexes.
4. Add normal requests to the FIFO queue.
5. Add urgent requests to the priority heap.
6. Dispatch urgent requests before normal requests.
7. Mark parcels in transit as delivered.
8. Undo the latest status-changing operation, including queue/heap restoration where required.
9. Display pending normal and urgent requests.
10. Display customer and parcel records.
11. Display BST and AVL in-order traversals.
12. Add city locations and roads.
13. Display both graph representations.
14. Perform BFS and DFS and report destination reachability.
15. Find a shortest route and its total distance with Dijkstra's algorithm.
16. Generate a minimum delivery network with Prim's algorithm.
17. Compare BST and AVL heights.
18. Display delivery history and system statistics.

## Build instructions

### Windows with MinGW g++

Open Command Prompt or the VS Code terminal in the project folder and run:

```bash
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp Member1.cpp Member2.cpp Member3.cpp -o RouteWise.exe
```

Then run:

```bash
RouteWise.exe
```

### Linux or macOS

```bash
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp Member1.cpp Member2.cpp Member3.cpp -o RouteWise
./RouteWise
```

In VS Code, make sure all four `.cpp` files are included in the same compile command. Compiling only `main.cpp` will cause linker errors because the class implementations are in the other modules.

## Demonstration dataset

The application automatically loads four customers, eight parcels, eight city locations, and ten weighted roads at startup. All eight parcels are added to the dispatch system. The sample parcel IDs are inserted into the parcel trees in ascending order, which demonstrates the height difference between an ordinary BST and an AVL tree.

The same demonstration data is documented in `sample_dataset.txt`. The application remains open to additional customer, parcel, location, and road entries, so it is not limited to the sample dataset.

## Suggested demonstration sequence

1. Select `9` to inspect pending deliveries. Notice that urgent deliveries are shown in descending priority order and normal deliveries remain in arrival order.
2. Select `6` to process the next delivery. The highest-priority urgent request should be dispatched first.
3. Select `8` to undo that dispatch. The parcel should return to its previous pending state and its original queue/heap position.
4. Select `3` and search for `RW1007` to demonstrate hash lookup and the BST/AVL indexes.
5. Select `20` to compare tree heights. The sample IDs are inserted in ascending order, so the BST becomes skewed while the AVL tree balances itself.
6. Select `16` or `17` and enter `Warehouse` as the starting location and `Airport` as the destination.
7. Select `18` and use the same endpoints to display the shortest route and distance.
8. Select `19` to generate the minimum spanning network.
9. Select `15` to display the adjacency list and adjacency matrix.
10. Add another customer, parcel, city, or road to demonstrate that records are not restricted to the sample dataset.

## Time-complexity discussion

Let `n` be the number of parcels/customers, `V` the number of graph vertices, and `E` the number of graph edges.

| Operation | Time complexity | Notes |
|---|---:|---|
| Customer registration | O(n) | Appending to the singly linked customer list |
| Parcel registration | O(n) | Customer/duplicate validation and linked-list append; hash insertion is expected O(1) |
| Hash lookup | Expected O(1), worst O(n) | Linear probing; resizing rehashes entries in O(n) |
| Normal queue enqueue/dequeue | O(1) | Linked queue with front and rear pointers |
| Restore normal request by arrival sequence | O(n) | Finds the correct insertion position |
| Urgent heap insertion/removal of top | O(log n) | Binary heap operations |
| Remove a specific urgent request | O(n) | Finds the parcel in the heap, then restores heap order |
| BST search/insertion | Average O(log n), worst O(n) | A sorted insertion sequence can skew the ordinary BST |
| AVL search/insertion | O(log n) | Rotations maintain logarithmic height |
| In-order tree traversal | O(n) | Visits every tree node once |
| BFS and DFS | O(V + E) | Traversal uses the adjacency-list representation |
| Dijkstra in this implementation | O(V²) | Uses an adjacency matrix and linear selection of the next vertex |
| Prim in this implementation | O(V²) | Uses an adjacency matrix and linear selection of the next vertex |
| Graph storage | O(V² + E) | Matrix O(V²), adjacency lists O(V + E) |

## Memory management

- Customer and parcel records are allocated with `new` and released by `CustomerParcelManager`.
- Hash-table storage is allocated dynamically and released by the manager destructor.
- Queue nodes, tree nodes, heap arrays, graph vertices, adjacency-list nodes, matrices, and traversal arrays are released by their owning class or function.
- Tree nodes store non-owning pointers to parcels; they do not delete parcel records. The manager remains the owner of parcel objects.
- The graph traversal methods release temporary arrays before returning.

## Important implementation notes

- Priority values are accepted from `1` to `10`; a larger value means a more urgent delivery.
- Road distances must be positive integers.
- Roads are undirected.
- Dijkstra's algorithm assumes non-negative edge weights; RouteWise enforces positive road distances.
- A parcel can be queued only while its status is `Registered`.
- A parcel can be marked `Delivered` only after it reaches `In Transit`.
- The undo stack records status-changing operations. Adding a request and processing a request are both undoable, including their effect on the relevant dispatch structure.
- The sample data is loaded in memory at startup. Persistent file saving/loading is not included because it is an optional enhancement in the project specification.

## Screenshots for submission

Run the program and capture screenshots of:

- Parcel registration and the customer/parcel record lists.
- Pending deliveries showing urgent heap priority order and normal queue order.
- A parcel tracking lookup.
- The undo operation restoring a processed request.
- BST and AVL height comparison.
- BFS/DFS traversal output.
- Dijkstra shortest-route output.
- Prim minimum-spanning-network output.

Add the captured images to a `screenshots` folder before publishing the repository on GitHub.
