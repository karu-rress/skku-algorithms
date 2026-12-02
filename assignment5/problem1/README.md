# MSTs in a Graph

In a graph, the minimum spanning tree (MST) is not unique. Given a connected, undirected graph with weighted edges and no loops, your task is to determine, for each edge, whether it appears in (1) all MSTs, (2) at least one MST, or (3) no MSTs.

- For (1), print `all`
- For (2), print `at least one` 
- For (3), print `none`

## Input
Input is read from file **input.txt**.
- The first line contains $n$ and $m$ – the number of vertices and edges
- Each of the next $m$ lines contains three values: indices of two vertices and the distance between them

## Output
Output is written to file **output.txt**
- Consisting of $m$ lines, each of them is the answer for each edge. In each line, output the two indices of the edge and its answer. **The sequence of edges is the same as that in the input**.

## Example
| input.txt | output.txt |
|-----------|------------|
| 4 5       | 1 2 none |
| 1 2 101   | 1 3 all |
| 1 3 100   | 2 3 at least one |
| 2 3 2     | 2 4 at least one |
| 2 4 2     | 3 4 all |
| 3 4 1     |            |

**Example explanation:**
Input graph:  
![Input graph](./fig1.png)

Two MSTs of the input graph:  
![Two MSTs](./fig2.png)
 
- Edge (1,2) does not belong to any MST $\rightarrow$ print `none`
- Edge (1,3) belongs to all MSTs $\rightarrow$ print `all`
- Edge (2,3) belongs to one MST $\rightarrow$ print `at least one`
- Edge (2,4) belongs to one MST $\rightarrow$ print `at least one`
- Edge (3,4) belongs to all MSTs $\rightarrow$ print `all`

## Limitation
- $2 ≤ n ≤ 2×10^5$
- Running time < 2 seconds
