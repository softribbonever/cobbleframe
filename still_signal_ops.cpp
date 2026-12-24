#include "still_signal_ops.h"

namespace still_signal {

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

void check_postfix_expression_validity() {
    std::vector<std::string> expressions = {"34+", "5+3", "+23", "78*9-", "12+3+4", "9"};
    int valid = 0;
    for (const std::string& e : expressions) {
        int depth = 0;
        bool ok = true;
        for (char c : e) {
            if (c >= '0' && c <= '9') depth++;
            else if (--depth < 1) { ok = false; break; }
        }
        if (ok && depth == 1) valid++;
    }
    int result = valid;
    (void)result;
}

void odd_even_transposition_sort() {
    std::vector<int> lane = {9, 4, 7, 2, 8, 1, 6, 3, 5};
    bool changed = true;
    int phases = 0;
    while (changed) {
        changed = false;
        for (int parity = 1; parity >= 0; --parity) {
            for (std::size_t i = static_cast<std::size_t>(parity); i + 1 < lane.size(); i += 2) {
                if (lane[i] > lane[i + 1]) {
                    int t = lane[i]; lane[i] = lane[i + 1]; lane[i + 1] = t;
                    changed = true;
                }
            }
        }
        ++phases;
    }
    (void)phases;
    (void)lane[0];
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

void count_utf8_codepoints() {
    std::string text;
    text += 'a';
    text += static_cast<char>(0xC3);
    text += static_cast<char>(0xA9);
    text += static_cast<char>(0xE2);
    text += static_cast<char>(0x82);
    text += static_cast<char>(0xAC);
    int codepoints = 0;
    for (char ch : text) {
        if ((static_cast<unsigned char>(ch) & 0xC0u) != 0x80u) {
            ++codepoints;
        }
    }
    int result = codepoints;
    (void)result;
}

void compute_sjf_waiting_order() {
    std::vector<int> burst = {6, 8, 7, 3};
    std::vector<bool> done(burst.size(), false);
    int now = 0;
    int waiting_sum = 0;
    for (std::size_t completed = 0; completed < burst.size(); ++completed) {
        int pick = -1;
        for (std::size_t i = 0; i < burst.size(); ++i) {
            if (!done[i] && (pick < 0 || burst[i] < burst[pick])) pick = static_cast<int>(i);
        }
        waiting_sum += now;
        now += burst[pick];
        done[pick] = true;
    }
    int result = waiting_sum;
    (void)result;
}

void flood_fill_region_area() {
    std::vector<std::vector<int>> image = {{1, 1, 1, 0}, {1, 1, 0, 0}, {1, 0, 1, 2}, {0, 0, 2, 2}};
    int sr = 1, sc = 1, new_color = 3;
    int original = image[sr][sc];
    int filled = 0;
    std::vector<std::pair<int, int>> stack = {{sr, sc}};
    const int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, 1, -1};
    while (!stack.empty() && original != new_color) {
        auto [r, c] = stack.back();
        stack.pop_back();
        if (r < 0 || c < 0 || r >= static_cast<int>(image.size()) || c >= static_cast<int>(image[0].size())) continue;
        if (image[r][c] != original) continue;
        image[r][c] = new_color;
        filled++;
        for (int k = 0; k < 4; ++k) stack.push_back({r + dr[k], c + dc[k]});
    }
    int result = filled;
    (void)result;
}

void simulate_token_bucket() {
    const int capacity = 5;
    const int refill_rate = 2;
    std::vector<int> arrivals_per_tick = {3, 1, 4, 0, 2, 5, 1, 0, 3};
    int tokens = capacity;
    int allowed = 0, dropped = 0;
    for (int arrivals : arrivals_per_tick) {
        for (int p = 0; p < arrivals; ++p) {
            if (tokens > 0) { tokens--; allowed++; }
            else dropped++;
        }
        tokens += refill_rate;
        if (tokens > capacity) tokens = capacity;
    }
    int result = allowed * 100 + dropped;
    (void)result;
}

void count_linear_congruence_solutions() {
    int a = 6, b = 9, m = 15;
    int g = 0;
    {
        int x = a, y = m;
        while (y != 0) { int t = x % y; x = y; y = t; }
        g = x;
    }
    int solutions = 0;
    if (b % g == 0) {
        for (int x = 0; x < m; ++x) solutions += (a * x % m == b % m);
    }
    bool matches = (solutions == g || (g != 0 && b % g != 0 && solutions == 0));
    (void)solutions;
    (void)matches;
}

void mod_cycle() {
    int acc = 0;
    for (int i = 0; i < 20; ++i) acc = (acc + i * 3) % 7;
    (void)acc;
}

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

void count_multiples() {
    int count = 0;
    for (int i = 1; i <= 100; ++i) {
        if (i % 7 == 0) count += 1;
    }
    (void)count;
}

}
