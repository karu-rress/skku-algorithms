# Garden Water Supply

Jinwoo needs to water his garden using an automatic watering system. Once enough water is supplied to the system, it handles the watering process by itself. The system consumes exactly **one liter of water per minute**. It can store at most $c$ liters of water, and initially it contains $c_0$ liters. Jinwoo wants the system to operate continuously for $m$ minutes. Therefore, at the beginning of every minute from $0$ to $(m - 1)$, there must be at least one liter of water in the system.  

Jinwoo asks $n$ friends to help supply additional water.

Friend $i$:
- arrives at the beginning of minute t_i,
- can bring at most a_i liters of water, and
- charges b_i dollars for each liter brought.

Before watering begins, Jinwoo decides how many liters each friend should bring. The amount brought by friend $i$ must be an integer between $0$ and $a_i$. When a friend arrives, all the water brought by that friend is immediately poured into the watering system. If the amount of water exceeds the remaining capacity of the system, the excess water is discarded. If a friend arrives at exactly the same minute when the system would otherwise run out of water, the friend can pour the water in quickly enough to keep the system operating. Jinwoo wants to keep the watering system working for all $m$ minutes while paying the **minimum possible total cost**.

Determine the minimum amount Jinwoo has to pay. If it is impossible to keep the system operating for the required time, output $-1$.

## Input
Input is read from the text file **input.txt**.
- The first line contains four integers: $n$ $m$ $c$ $c_0$
- where:
  - $n$ is the number of friends,
  - $m$ is the number of minutes the system must operate,
  - $c$ is the maximum capacity of the watering system, and
  - $c_0$ is the initial amount of water in the system.
- Each of the next $n$ lines contains three integers: $t_i$   $a_i$   $b_i$
- where:
  - $t_i$ is the arrival time of friend $i$,
  - $a_i$ is the maximum amount of water the friend can bring, and
  - $b_i$ is the cost of one liter of water from that friend.

The friends are **not necessarily given in order of arrival time**.

## Output
Output is written to the text file **output.txt**.  
The file contains a single integer denoting the minimum total amount Jinwoo must pay to keep the watering system operating for $m$ minutes, or $-1$ if it is impossible.

Example:

| input.txt | output.txt |
|---------|----------|
| 1 5 4 2 | 6 |
| 2 4 2 |  |

## Example explanation
- Initial water: 2 liters
- 5 minutes in total $\rightarrow$ Additional water needed after 2-th minute: 3 liters
- Cost per liter: 2 dollars
- Minimum cost: 3 × 2 = 6

## Limitation
- Running time < 2 seconds
- $0 ≤ n ≤ 500,000$
- $2 ≤ m ≤ 10^9$
- $1 ≤ c_0 ≤ c ≤ 10^9$
- $0 < t_i < m$
- $1 ≤ a_i ≤ c$
- $1 ≤ b_i ≤ 10^9$
