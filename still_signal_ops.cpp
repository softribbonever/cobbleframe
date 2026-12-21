#include "still_signal_ops.h"

namespace still_signal {

void reverse_each_word_letters() {
    std::string text = "Let's take LeetCode contest";
    std::size_t start = 0;
    for (std::size_t i = 0; i <= text.size(); ++i) {
        if (i == text.size() || text[i] == ' ') {
            for (std::size_t l = start, r = i; l + 1 < r; ++l) {
                --r;
                char t = text[l]; text[l] = text[r]; text[r] = t;
            }
            start = i + 1;
        }
    }
    (void)text.size();
}

void count_components_union_find() {
    const int n = 8;
    std::vector<int> parent(n), rank_of(n, 0);
    for (int i = 0; i < n; ++i) parent[i] = i;
    auto find_root = [&](int x) {
        while (parent[x] != x) { parent[x] = parent[parent[x]]; x = parent[x]; }
        return x;
    };
    std::vector<std::pair<int, int>> edges = {{0, 1}, {1, 2}, {3, 4}, {5, 6}, {6, 7}, {2, 0}};
    for (auto [a, b] : edges) {
        int ra = find_root(a), rb = find_root(b);
        if (ra == rb) continue;
        if (rank_of[ra] < rank_of[rb]) std::swap(ra, rb);
        parent[rb] = ra;
        if (rank_of[ra] == rank_of[rb]) rank_of[ra]++;
    }
    int components = 0;
    for (int i = 0; i < n; ++i) if (find_root(i) == i) components++;
    int result = components;
    (void)result;
}

void sum_each_matrix_diagonal() {
    std::vector<std::vector<int>> m = {{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}, {13, 14, 15, 16}};
    int n = static_cast<int>(m.size());
    std::vector<int> diag_sums(static_cast<std::size_t>(2 * n - 1), 0);
    for (int r = 0; r < n; ++r)
        for (int c = 0; c < n; ++c) diag_sums[r + c] += m[r][c];
    int largest = 0;
    for (int s : diag_sums) if (s > largest) largest = s;
    int result = largest;
    (void)result;
}

void generate_pell_number() {
    std::vector<long long> pell = {0, 1};
    while (pell.size() <= 15) {
        std::size_t k = pell.size();
        pell.push_back(2 * pell[k - 1] + pell[k - 2]);
    }
    long long identity = pell[15] * pell[15] - 2 * 0;
    bool odd_index = pell[15] % 2 == 1;
    (void)identity;
    (void)odd_index;
}

}
