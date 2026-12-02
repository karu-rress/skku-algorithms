# Minimum value

You're given two sequences, P and Q, each containing $n$ numbers. You're allowed to pick two positions in sequence Q and exchange their values — but you may do this **at most one time** (skipping the swap entirely is also a valid choice). Your goal is to make the following sum of absolute differences as small as possible:  
$∑_{i=1}^n ∣ P_i-Q_i ∣$  

## Input
Input is read from the text file **input.txt**, consisting of: 
- Line 1: a single integer $n$, where $1 ≤ n ≤ 200,000$
- Line 2: $n$ space-separated integers representing $P_1$ through $P_n$, each between $1$ and $10⁹$
- Line 3: $n$ space-separated integers representing $Q_1$ through $Q_n$, each between $1$ and $10⁹$

## Output
Output is written to the text file **output.txt**, containing a single number representing the minimum possible sum of absolute differences.

## Example
| input.txt | output.txt |
|-----------|------------|
| 5         | 4          |
| 5 4 3 2 1 |            |
| 1 2 3 4 5 |            |

**Example explanation:**
- Swap the first and fifth element in the second array, after that, it becomes $[5, 2, 3, 4, 1]$
- The minimum possible value would be $|5-5|+|4-2|+|3-3|+|2-4|+|1-1| = 4$

## Limitation
- Running time < 2 seconds
