# Module Deployment

A software system consists of $n$ modules numbered from 1 to n. Some modules depend on other modules and therefore must be deployed in a specific order. Each dependency is represented by a pair $(u, v)$, which means that module $u$ must be deployed before module $v$.

You must assign the deployment ranks $1,2,…,n$ to the $n$ modules so that **each rank is used exactly once**. A smaller rank means that the module is deployed earlier. Therefore, every dependency $(u, v)$ must satisfy $rank_u  < rank_v$.

The dependency graph is guaranteed to contain no directed cycle, so at least one valid deployment assignment always exists.

Among all valid assignments, choose one according to the following priority:
- First, minimize the deployment rank of module 1. 
- If several assignments satisfy this condition, minimize the deployment rank of module 2. 
- Continue in the same manner for modules $3,4,…,n$.

In other words, the sequence $(rank_1 ,rank_2 ,…,rank_n )$ must be the smallest possible when compared from left to right. Your task is to determine the deployment rank assigned to every module.

## Input
Input is read from the text file **input.txt** consisting of:
- The first line contains two integers $n$ and $m$, where $2 ≤ n ≤ 10^5$ and $1 ≤ m ≤ 10^5$.
- Each of the following $m$ lines contains two integers $u$ and $v$, indicating that module $u$ must be deployed before module $v$.
- There are no duplicate dependency pairs.
- The dependency graph may be disconnected.
- It is guaranteed that the dependency graph contains no directed cycle.

## Output
Output is written to the text file **output.txt** consisting of $n$ space-separated integers $rank_1 ,rank_2 ,…,rank_n$, where the $i$-th value is the deployment rank assigned to module $i$.  
The values are listed in **module-number order**, not in deployment order.

## Example
| input.txt | output.txt |
|-----------|------------|
| 5 4       | 3 5 4 1 2  |
| 5 1       |            |
| 4 1       |            |
| 5 2       |            |
| 3 2       |            |	

**Example explanation:**
- Module 5 must be deployed before modules 1 and 2. 
- Module 4 must be deployed before module 1. 
- Module 3 must be deployed before module 2. 
- The assigned ranks are $[3,5,4,1,2]$, so the actual deployment order is $4,5,1,3,2$. 
- This assignment satisfies all dependency conditions and gives the smallest possible rank sequence in module-number order.

## Limitation
- Time limit per test: 2 seconds
- $2 ≤ n ≤ 10^5$
- $1 ≤ m ≤ 10^5$
