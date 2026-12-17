# Task 1: Algorithms for BFS and DFS

Both are graph traversal algorithms. They visit every vertex reachable from a
start vertex exactly once. The only real difference is the data structure that
decides which vertex is visited next.

| | BFS (Breadth-First Search) | DFS (Depth-First Search) |
|---|---|---|
| Strategy | Visit all neighbours first, then go one level deeper | Go as deep as possible, then backtrack |
| Data structure | Queue (FIFO) | Stack (LIFO) or recursion |
| Finds shortest path (unweighted)? | Yes | No |
| Time complexity | O(V + E) adjacency list, O(V^2) adjacency matrix | O(V + E) adjacency list, O(V^2) adjacency matrix |
| Space complexity | O(V) | O(V) |
| Typical uses | Shortest path, level-order, nearest neighbour | Cycle detection, topological sort, connected components, maze solving |

---

## Algorithm 1: BFS

**Input:** Graph G(V, E), start vertex `s`
**Output:** Vertices in BFS order

```
BFS(G, s)
1.  Create an empty queue Q
2.  Create a visited[] array, set every entry to false
3.  visited[s] = true
4.  Enqueue(Q, s)
5.  while Q is not empty
6.      v = Dequeue(Q)
7.      print v
8.      for each neighbour w of v
9.          if visited[w] == false
10.             visited[w] = true
11.             Enqueue(Q, w)
12. end while
```

**Steps in words**
1. Mark the start vertex as visited and put it in the queue.
2. Remove the vertex at the front of the queue and print it.
3. Look at all its unvisited neighbours, mark each as visited and add them to the back of the queue.
4. Repeat steps 2 and 3 until the queue is empty.

---

## Algorithm 2: DFS (recursive)

**Input:** Graph G(V, E), start vertex `s`
**Output:** Vertices in DFS order

```
DFS(G, v)
1.  visited[v] = true
2.  print v
3.  for each neighbour w of v
4.      if visited[w] == false
5.          DFS(G, w)
```

Before the first call, set every entry of `visited[]` to false, then call `DFS(G, s)`.

**Steps in words**
1. Mark the current vertex as visited and print it.
2. Pick an unvisited neighbour and repeat the whole process from that neighbour.
3. When a vertex has no unvisited neighbours left, return (backtrack) to the previous vertex.
4. Stop when the recursion returns to the start vertex with nothing left to visit.

### DFS (iterative, using an explicit stack)

```
DFS_Iterative(G, s)
1.  Create an empty stack S
2.  Create a visited[] array, set every entry to false
3.  Push(S, s)
4.  while S is not empty
5.      v = Pop(S)
6.      if visited[v] == false
7.          visited[v] = true
8.          print v
9.          for each neighbour w of v
10.             if visited[w] == false
11.                 Push(S, w)
12. end while
```

---

## Worked example

Graph (undirected), start vertex 0:

```
        0
       / \
      1   2
     / \  / \
    3  4 5   6
```

Adjacency list: 0:{1,2}  1:{0,3,4}  2:{0,5,6}  3:{1}  4:{1}  5:{2}  6:{2}

**BFS trace**

| Step | Dequeued | Queue after step | Output so far |
|---|---|---|---|
| 1 | 0 | 1, 2 | 0 |
| 2 | 1 | 2, 3, 4 | 0 1 |
| 3 | 2 | 3, 4, 5, 6 | 0 1 2 |
| 4 | 3 | 4, 5, 6 | 0 1 2 3 |
| 5 | 4 | 5, 6 | 0 1 2 3 4 |
| 6 | 5 | 6 | 0 1 2 3 4 5 |
| 7 | 6 | (empty) | 0 1 2 3 4 5 6 |

**BFS order: 0 1 2 3 4 5 6**

**DFS trace**

0 -> 1 -> 3 (dead end, backtrack to 1) -> 4 (dead end, backtrack to 1, then 0) -> 2 -> 5 (backtrack to 2) -> 6

**DFS order: 0 1 3 4 2 5 6**

---

## Key points to remember

- Always keep a `visited[]` array, otherwise cycles cause infinite loops.
- BFS = queue, level by level. DFS = stack/recursion, deep first.
- Neighbours are visited in increasing vertex number when an adjacency matrix is scanned left to right, so the output order depends on how the graph is stored.
- For a disconnected graph, run the traversal from every unvisited vertex to cover all components.
