# Linear Ball Configuration

A sequence of $n$ positions is given. Every position is either vacant or occupied by exactly one ball. The initial configuration contains at least one occupied position and at least one vacant position. During one operation, a ball may be shifted to a vacant position immediately next to it. Therefore, a move is allowed only between positions $i$ and $(i + 1)$, where $1 ≤ i < n$.

The first and the last positions are not considered adjacent. Starting from the given configuration, exactly $k$ operations must be performed. After these operations, different final configurations may be obtained. Two configurations are considered different if there exists at least one position that is occupied in one configuration and vacant in the other.

Determine the number of distinct configurations after exactly $k$ operations.  
Since the result may be large, output it modulo $1,000,000,007$.

## Input
Input is read from the text file **input.txt**.
- The first line contains two integers $n$ and $k$:
  - $n$: the number of positions
  - $k$: the exact number of operations to perform
- The second line contains $n$ integers: $a_1, a_2, …, a_n$  
  where:
  - $a_i = 0$ means that position $i$ is empty. 
  - $a_i = 1$ means that position $i$ contains a ball.

## Output
Output is written to the text file **output.txt**.  
It contains one integer: the number of different ball arrangements that can be obtained after exactly $k$ moves, modulo $1,000,000,007$.

## Example
| input.txt | output.txt |
|-----------|------------|
| 4 1       | 3          |
| 1 0 1 0 |            |

**Example Explanation:**
Three arrangements are possible:
- 0 1 1 0 
- 1 0 0 1 
- 1 1 0 0

## Limitation
- Time limit per test: 2 seconds
- $2 ≤ n ≤ 1500$
- $1 ≤ k ≤ 1500$
