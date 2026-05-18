Cycle Enumeration in Undirected Graphs
An algorithm to enumerate all 6-length cycles in an undirected graph using a randomised 4-colour partition and pre-computed lookup tables. Cycles are written to sixcycles.txt.

How It Works
The algorithm avoids the brute-force O(n⁶) enumeration by exploiting structure across four vertex classes. At a high level:

Colour partition — vertices are randomly assigned to four disjoint sets A, B, C, D.
Table construction — for every B–C edge, the algorithm builds four auxiliary maps:

Na_c[a,c] → set of B-neighbours shared by vertex a and c
Nb_d[b,d] → set of C-neighbours shared by b and d
Pa_d[a,d] → B-vertices that act as a "bridge" between a (in A) and d (in D)
Qa_d[a,d] → C-vertices that act as a "bridge" between a and d
Ra_d[a,d] → (b,c) pairs that form a unique single bridge between a and d


Cycle reporting — for every (a, d) pair, six structural cycle types are enumerated using the pre-built tables, covering all ways a 6-cycle can span the four colour classes.

A valid 6-cycle has the form: a – b – c – d – c' – b' – a where a ∈ A, b,b' ∈ B, c,c' ∈ C, d ∈ D, with all internal vertices distinct.

Complexity
PhaseCurrentWith unordered_set membershipcolorPartitionO(n)O(n)computeTablesO(n·m·Δ) ≈ O(n⁴) denseO(m·Δ) ≈ O(n³) 
denseReportCycle O(n² + output)
OverallO(n⁴) 
denseO(n³) 
denseSpaceO(m·Δ)O(m·Δ)

Note: The dominant bottleneck in computeTables is std::find() on plain std::vector for partition membership checks — each call is O(n). Replacing A/B/C/D with unordered_set<int> reduces each lookup to O(1) and brings the overall complexity down to O(n³) on dense graphs.


Build & Run
Requirements: C++17 or later, any standard compiler (g++, clang++, MSVC).
bash# Compile
g++ -O2 -std=c++17 -o cycle_enum main.cpp

# Run
./cycle_enum
Input format
Enter edges one per line as two space-separated integers. Enter -1 -1 to stop input and start computation.
start entering the edges
1 2
2 3
3 4
4 5
5 6
6 1
-1 -1
Vertices are 0-indexed integers. There is no need to declare the number of vertices or edges upfront — the adjacency list is built dynamically.
Output
All discovered 6-cycles are written to sixcycles.txt in the working directory, one cycle per line:
1 2 3 4 5 6 1
1 3 2 5 4 6 1
...
Each line is a closed walk: the first and last vertex are the same. Note that cycles may appear in multiple rotations or directions — deduplication is not performed.
here is the data set you can use directly 
https://snap.stanford.edu/data/email-Eu-core.html
Project Structure
.
├── main.cpp          # Full source — colour partition, table construction, cycle reporting
└── sixcycles.txt     # Output file (auto-created on run)

Known Limitations

No deduplication — the same 6-cycle can be reported multiple times (different starting vertices, reverse direction, or different (b,c) bridge assignments across colour classes).
Randomised partition — because vertices are randomly coloured, a cycle straddling colour boundaries differently may be missed in one run. Running multiple times with different seeds increases coverage.
No self-loop or multi-edge handling — the adjacency set (unordered_set<int>) prevents parallel edges, but self-loops would cause undefined behaviour.
find() on vectors — as noted above, membership checks use O(n) linear scans. For graphs with more than ~500 vertices, replacing the partition vectors with unordered_set<int> is strongly recommended.


Potential Improvements

Replace vector<int> partitions with unordered_set<int> for O(1) membership — reduces computeTables from O(n⁴) to O(n³).
Add cycle deduplication using canonical form (smallest vertex first, lexicographic ordering).
Support file-based input for large graphs.
Run multiple random colour partitions automatically and merge results.
Parallelise the outer (a, d) loop in ReportCycle1 using OpenMP.


References

Alon, N., Yuster, R., & Zwick, U. (1997). Finding and counting small subgraphs via the inclusion–exclusion principle. — foundational work on colour-coding for cycle detection.
Björklund, A., Husfeldt, T., Kaski, P., & Koivisto, M. (2009). Counting paths and packings in halves. ESA 2009.
