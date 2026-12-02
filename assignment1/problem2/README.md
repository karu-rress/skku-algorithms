# Sample Reassignment

A laboratory has $n$ incubators. Incubator $i$ operates at a fixed temperature index $p_i$. One biological sample is currently assigned to each incubator, and the sample assigned to incubator $i$ has a preferred temperature index $q_i$.
The mismatch cost at incubator $i$ is defined as:  
  $∣p_i - q_i∣$  
Before the experiment begins, the laboratory manager may exchange the samples assigned to **at most one pair of incubators**. The incubator settings cannot be changed, and each sample keeps its own preferred temperature index.

Your task is to determine the minimum possible total mismatch cost over all incubators after making at most one exchange.

## Input
Input is read from the text file **input.txt** consisting of:
- The first line contains one integer $n$ — the number of incubators.
- The second line contains $n$ integers $p_1, p_2, …, p_n$ — the fixed temperature indices of the incubators.
- The third line contains $n$ integers $q_1, q_2, …, q_n$ — the preferred temperature indices of the currently assigned samples.

## Output
Output is written to the text file **output.txt**. It contains a single integer denoting the minimum possible total mismatch cost after exchanging the assignments of at most one pair of samples.

## Example
| input.txt | output.txt |
|-----------|------------|
| 5         | 12         |
| 18 30 25 40 22 |            |
| 28 20 26 35 24 |            |

**Example explanation:**
Initially, the total mismatch cost is  
$∣18-28∣ + ∣30-20∣ + ∣25-26∣ + ∣40-35∣ + ∣22-24∣$  
$= 10 + 10 + 1 + 5 + 2 = 28$.  
Exchange the samples assigned to incubators 1 and 2. The preferred temperature indices then become:  
$[20, 28, 26, 35, 24]$  
The new total mismatch cost is  
$∣18-20∣ + ∣30-28∣ + ∣25-26∣ + ∣40-35∣ + ∣22-24∣$  
$= 2 + 2 + 1 + 5 + 2 = 12$.  
No other allowed exchange produces a smaller total mismatch cost. The answer is 12.

## Limitation
- Running time < 2 seconds 
- $1 ≤ n ≤ 2×10^5$
- $1 ≤ p_i, q_i ≤ 10^9$
