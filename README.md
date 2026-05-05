# GitHub Friend Recommendation System Based on Link Prediction

![C++](https://img.shields.io/badge/C++17-%2300599C.svg?style=for-the-badge&logo=c%2B%2B&logoColor=white)
![Python](https://img.shields.io/badge/Python_3.8+-%2314354C.svg?style=for-the-badge&logo=python&logoColor=white)
![Discrete Mathematics](https://img.shields.io/badge/Discrete_Mathematics-Graph_Theory-4EAA25.svg?style=for-the-badge)

## I. OVERVIEW

- **Topic:** Application of Similarity Graphs and Link Prediction theories to develop a Follower Recommendation System within the GitHub social network.
- **Objective:** To build an automated pipeline demonstrating Recommender Systems via Link Prediction (inferring future links) and Similarity Graphs based on empirical user-item interactions.
- **Core Technologies:** Python (for automated Data Mining and Feature Extraction via REST API) and C++ (for core algorithmic processing and graph computations).

---

## II. GRAPH DATA MODELING

The theoretical foundation of this system relies heavily on operations within topological graph spaces.

### 1. Bipartite Graph Initialization
Empirical data collected from the GitHub API is mathematically modeled into an undirected **Bipartite Graph** denoted as $G = (U, V, E)$, where:
- **Vertex Set $U$:** Represents the target community consisting of GitHub **Users** (including the focal/target user and their immediate topological neighbors/followers).
- **Vertex Set $V$:** Represents the **Repositories** (source code projects).
- **Edge Set $E$:** An undirected edge $e = (u, v) \in E$ exists if and only if a user $u \in U$ has "Starred" (explicitly expressed interest in) a repository $v \in V$.

### 2. Bipartite Projection (One-Mode Projection)
The primary objective of the recommendation engine is to infer missing or future links strictly between users ($U \times U$), rather than between users and repositories. Consequently, the system executes a mathematical **Bipartite Projection**. 

This operation transforms the initial Bipartite Graph $G(U, V)$ into a one-mode **Similarity Graph** containing only vertices from set $U$. In this newly projected topological space, an edge between two users $u_1$ and $u_2$ is established, and its weight is determined by the degree of neighborhood overlap (i.e., the mathematical intersection of the repository sets they have mutually interacted with).

---

## III. SIMILARITY METRICS & PREDICTION

To quantify the topological proximity between vertices in the projected Similarity Graph, the system utilizes local similarity indices:

- **Common Neighbors (Intersection Size):** Measures the absolute cardinality of the intersection between the neighborhood sets of $u_1$ and $u_2$.
- **Jaccard Coefficient:** A normalized metric calculating the ratio of the intersection size to the union size of their respective neighborhoods, providing a robust similarity score $\in [0, 1]$.

Users with the highest empirical Jaccard scores are generated as the final output, representing highly probable future connections (Friend Recommendations).

## How to Run

1. Ensure Python 3 and a C++17 compiler (`g++`) are installed.
2. Execute the automation script:
   ```bash
   bash run.sh
   ```
3. Input the target GitHub URL when prompted. The system will automatically crawl the topological network, compile the C++ core, and compute the mathematical predictions.