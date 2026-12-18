# DSA Task 4: BFS and DFS

This repository contains:

- `README.md`: the algorithms for BFS and DFS (part i)
- `main.cpp`: a C++ program that implements both (part ii)

---

## Part (i): The Algorithms

Both algorithms **traverse a graph**: they visit every vertex reachable from a starting vertex exactly once. They differ in the order they visit vertices.

| | BFS (Breadth-First Search) | DFS (Depth-First Search) |
|---|---|---|
| Idea | Visit all neighbours first, then their neighbours (level by level) | Go as deep as possible along one path, then backtrack |
| Data structure | **Queue** (FIFO) | **Stack** (LIFO) or recursion |
| Finds shortest path (unweighted)? | Yes | No |
| Time complexity | O(V + E) | O(V + E) |
| Space complexity | O(V) | O(V) |

*V = number of vertices, E = number of edges (graph stored as an adjacency list).*

### BFS Algorithm

```
BFS(Graph, start):
    1. Create an empty queue Q
    2. Create a visited[] array, all set to false
    3. Mark start as visited and enqueue start into Q
    4. While Q is not empty:
         a. u = dequeue from Q
         b. Process (print) u
         c. For each neighbour v of u:
                if v is not visited:
                    mark v as visited
                    enqueue v into Q
    5. Stop
```

### DFS Algorithm (recursive)

```
DFS(Graph, u, visited):
    1. Mark u as visited
    2. Process (print) u
    3. For each neighbour v of u:
           if v is not visited:
               DFS(Graph, v, visited)
```

### DFS Algorithm (iterative, using a stack)

```
DFS_Iterative(Graph, start):
    1. Create an empty stack S
    2. Create a visited[] array, all set to false
    3. Push start onto S
    4. While S is not empty:
         a. u = pop from S
         b. If u is already visited, go to step 4
         c. Mark u as visited and process (print) u
         d. For each neighbour v of u (in reverse order):
                if v is not visited:
                    push v onto S
    5. Stop
```

### Worked Example

Graph (undirected), starting at vertex 0:

```
Edges: 0-1, 0-2, 1-3, 1-4, 2-5, 4-5, 5-6

Adjacency list:
  0 -> 1 2
  1 -> 0 3 4
  2 -> 0 5
  3 -> 1
  4 -> 1 5
  5 -> 2 4 6
  6 -> 5
```

**BFS trace** (queue shown after each step):

| Step | Dequeued | Queue after |
|---|---|---|
| 1 | 0 | [1, 2] |
| 2 | 1 | [2, 3, 4] |
| 3 | 2 | [3, 4, 5] |
| 4 | 3 | [4, 5] |
| 5 | 4 | [5] |
| 6 | 5 | [6] |
| 7 | 6 | [] |

**BFS order: 0 1 2 3 4 5 6**

**DFS trace:** 0 → 1 → 3 (dead end, backtrack to 1) → 4 → 5 → 2 (dead end, backtrack to 5) → 6

**DFS order: 0 1 3 4 5 2 6**

Notice how BFS spreads out level by level, while DFS dives deep before coming back.

---

## Part (ii): The Program

`main.cpp` implements a `Graph` class (adjacency list) with:

- `bfs(start)`: uses `std::queue`
- `dfs(start)`: recursive, uses the call stack
- `dfsIterative(start)`: uses `std::stack`

When run, you can use the built-in sample graph or enter your own.

### How to compile and run

```bash
g++ -std=c++11 -o main main.cpp
./main
```

On Windows (MinGW): `g++ -o main.exe main.cpp` then `main.exe`

### Sample output

```
Adjacency list:
  0 -> 1 2
  1 -> 0 3 4
  2 -> 0 5
  3 -> 1
  4 -> 1 5
  5 -> 2 4 6
  6 -> 5

BFS from 0: 0 1 2 3 4 5 6
DFS (recursive) from 0: 0 1 3 4 5 2 6
DFS (iterative) from 0: 0 1 3 4 5 2 6
```