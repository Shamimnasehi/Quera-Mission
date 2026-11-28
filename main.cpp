/*
 * Quera - "Mission" (ماموریت)
 *
 * Problem: given a permutation a and a partially filled array b (-1 = unknown),
 * complete b into a permutation with a[b[i]] = b[a[i]] for all i (a and b
 * commute), choosing the lexicographically smallest one, or report NO.
 *
 * Idea:
 *   b commutes with a  <=>  b(a(x)) = a(b(x)) for every x. So if b sends x to y,
 *   it must send a(x) to a(y), a(a(x)) to a(a(y)), and so on. Hence b maps each
 *   cycle of a onto a cycle of a with the same length, as a rotation:
 *       b(c[j]) = d[(j + shift) mod L].
 *   Conversely, any bijection between cycles of equal length, with any shift
 *   per cycle, gives a valid b.
 *
 *   1. Decompose a into cycles. Scanning starts in increasing order, so each
 *      cycle starts at its smallest element.
 *   2. Each known b[i] fixes the target cycle and shift of i's cycle. Fail if
 *      the lengths differ, two known values disagree, or two cycles want the
 *      same target.
 *   3. Remaining cycles, in increasing order of their smallest element i:
 *      b[i] can be any element of any still-free cycle of the same length
 *      (any rotation is allowed), so pick the free cycle with the smallest
 *      element and map i to it. Counts of free sources and free targets per
 *      length are always equal, so this greedy never gets stuck, and fixing
 *      the smallest open position first gives the lexicographic minimum.
 *
 * Complexity: O(n log n) time per test (ordered sets), O(n) memory.
 */

#include <cstdio>
#include <set>
#include <vector>

using namespace std;

const int UNKNOWN = -1;

struct TestCase {
    int n;
    vector<int> perm;     // a, 1-indexed
    vector<int> partial;  // b, 1-indexed, UNKNOWN where not given
};

struct Cycles {
    vector<vector<int>> list;  // list[c] = elements of cycle c in order x, a(x), ...
    vector<int> cycleOf;       // cycleOf[x] = index of x's cycle
    vector<int> indexInCycle;  // position of x inside its cycle
};

// Where b sends a cycle: onto cycle `target`, rotated by `shift`.
struct CycleMapping {
    int target = UNKNOWN;
    int shift = 0;
};

vector<int> readArray(int n) {
    vector<int> values(n + 1);
    for (int i = 1; i <= n; i++) scanf("%d", &values[i]);
    return values;
}

TestCase readTestCase() {
    TestCase test;
    scanf("%d", &test.n);
    test.perm = readArray(test.n);
    test.partial = readArray(test.n);
    return test;
}

Cycles decomposeIntoCycles(const vector<int>& perm, int n) {
    Cycles cycles;
    cycles.cycleOf.assign(n + 1, UNKNOWN);
    cycles.indexInCycle.assign(n + 1, 0);
    for (int start = 1; start <= n; start++) {
        if (cycles.cycleOf[start] != UNKNOWN) continue;
        vector<int> cycle;
        for (int x = start; cycles.cycleOf[x] == UNKNOWN; x = perm[x]) {
            cycles.cycleOf[x] = cycles.list.size();
            cycles.indexInCycle[x] = cycle.size();
            cycle.push_back(x);
        }
        cycles.list.push_back(cycle);
    }
    return cycles;
}

// Rotation that sends `from` to `to`; both are in cycles of length `length`.
int rotationBetween(const Cycles& cycles, int from, int to, int length) {
    return ((cycles.indexInCycle[to] - cycles.indexInCycle[from]) % length + length) % length;
}

// Applies the known values of b. Returns false if they contradict each other.
bool applyKnownValues(const vector<int>& partial, int n, const Cycles& cycles,
                      vector<CycleMapping>& mapping, vector<bool>& isTargetUsed) {
    for (int i = 1; i <= n; i++) {
        if (partial[i] == UNKNOWN) continue;
        int source = cycles.cycleOf[i];
        int target = cycles.cycleOf[partial[i]];
        int length = cycles.list[source].size();
        if ((int)cycles.list[target].size() != length) return false;

        int shift = rotationBetween(cycles, i, partial[i], length);
        CycleMapping& current = mapping[source];
        if (current.target == UNKNOWN) {
            if (isTargetUsed[target]) return false;  // b would not be injective
            current = {target, shift};
            isTargetUsed[target] = true;
        } else if (current.target != target || current.shift != shift) {
            return false;
        }
    }
    return true;
}

// Greedily maps every unmapped cycle to the free cycle of equal length that
// holds the smallest element.
void assignFreeCycles(int n, const Cycles& cycles, vector<CycleMapping>& mapping,
                      const vector<bool>& isTargetUsed) {
    int cycleCount = cycles.list.size();
    // freeByLength[L] = smallest elements of free target cycles of length L.
    vector<set<int>> freeByLength(n + 1);
    for (int c = 0; c < cycleCount; c++)
        if (!isTargetUsed[c]) freeByLength[cycles.list[c].size()].insert(cycles.list[c][0]);

    for (int i = 1; i <= n; i++) {
        int source = cycles.cycleOf[i];
        if (mapping[source].target != UNKNOWN) continue;
        // First visit of this cycle, so i is its smallest element.
        int length = cycles.list[source].size();
        set<int>& candidates = freeByLength[length];
        int smallest = *candidates.begin();
        candidates.erase(candidates.begin());
        mapping[source] = {cycles.cycleOf[smallest], rotationBetween(cycles, i, smallest, length)};
    }
}

vector<int> buildPermutation(int n, const Cycles& cycles, const vector<CycleMapping>& mapping) {
    vector<int> result(n + 1);
    for (int c = 0; c < (int)cycles.list.size(); c++) {
        const vector<int>& source = cycles.list[c];
        const vector<int>& target = cycles.list[mapping[c].target];
        int length = source.size();
        for (int j = 0; j < length; j++)
            result[source[j]] = target[(j + mapping[c].shift) % length];
    }
    return result;
}

void solveTestCase(const TestCase& test) {
    Cycles cycles = decomposeIntoCycles(test.perm, test.n);
    int cycleCount = cycles.list.size();
    vector<CycleMapping> mapping(cycleCount);
    vector<bool> isTargetUsed(cycleCount, false);

    if (!applyKnownValues(test.partial, test.n, cycles, mapping, isTargetUsed)) {
        puts("NO");
        return;
    }
    assignFreeCycles(test.n, cycles, mapping, isTargetUsed);

    vector<int> result = buildPermutation(test.n, cycles, mapping);
    puts("YES");
    for (int i = 1; i <= test.n; i++) printf("%d%c", result[i], i == test.n ? '\n' : ' ');
}

int main() {
    int testCount;
    scanf("%d", &testCount);
    while (testCount--) solveTestCase(readTestCase());
    return 0;
}
