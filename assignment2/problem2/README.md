# Valid Sequence

You are given a sequence of $n$ positive integers, $a_1, a_2, …, a_n$. Assume that there is an additional element $a_{n+1}$ placed immediately after the sequence such that $a_{n+1}<a_i$ for every $1 ≤ i ≤ n$. For each position $i$, consider the nearest position $j > i$ such that $a_j < a_i$. The sequence is called **valid** if, for every position $i$, $j - i ≤ k$. In other words, every element must have a strictly smaller element within the next $k$ positions to its right.

You may perform **at most** one swap. You can choose two positions $i < j$ and swap $a_i$  and $a_j$, but only if $a_j < a_i$.

Determine whether it is possible to make the sequence valid after performing at most one such swap.

## Input
Input is read from the text file **input.txt**, consisting of: 
- Line 1: Two integers $n$ and $k$, where $1 ≤ n ≤ 5×10^5$ and $1 ≤ k ≤ n$
- Line 2: $n$ space-separated integers $a_1, a_2, …, a_n$, each between 1 and 109

## Output
Output is written to the text file **output.txt**, containing:
- `YES` if the sequence can be made valid using at most one allowed swap
- `NO` otherwise

## Example
| input.txt | output.txt |
|-----------|------------|
| 5 4       | NO         |
| 2 3 5 2 5 |            |

**Example explanation:**
- For $a_1 = 2$, there is no strictly smaller element among $a_2, …, a_5$.
- Therefore, its nearest smaller element is the additional element $a_6$, at distance $6 - 1 = 5$. Since $5 > k = 4$, the sequence is not valid.
- The first element cannot be swapped with any later element because an allowed swap requires $a_i > a_j$, and no element to its right is smaller than 2.
Therefore, the sequence cannot be made valid using at most one allowed swap, so the answer is `NO`.

## Limitation
- Running time < 2 seconds
