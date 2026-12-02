# Road Construction

There are $n$ cities numbered from 1 to $n$, connected by bidirectional roads. There is at most one road connecting a pair of cities. You can travel from any city to any other city using the given roads. The government plans to convert all the roads into one-way roads. After the conversion, $r_i$ represents the number of cities reachable from city $i$ (include itself). Let $R$ be the minimum value among all $r_i$. Your task is to help the government make the conversion to maximize $R$.

## Input
Input is read from **input.txt** file consisting of:
- The first line contains two integers $n$ and $m$ – the number of cities and roads
- Each of the next $m$ lines contains two integers denoting a road from city $u$ to $v$

## Output
Output is written to **output.txt** file containing the maximum possible value of $R$.

## Example
| input.txt | output.txt |
|-----------|------------|
| 4 3       | 1          |
| 3 4       |            |
| 2 4       |            |
| 1 4       |            |

**Example explanation:**  
![Graphs](./fig1.png)  

In the output graph: $r_1=1$, $r_2=3$, $r_3=3$, $r_4=2 \rightarrow R = 1$  

## Limitations:
- $2 ≤ n ≤ 400,000$
- $1 ≤ m ≤ 400,000$
- Running time ≤ 4 seconds
