#include "lunar_lantern.h"

void count_polyline_turns() {
    int xs[7] = {0, 1, 2, 2, 3, 4, 4};
    int ys[7] = {0, 0, 0, 1, 1, 2, 3};
    int turns = 0;
    for (int i = 1; i < 6; ++i) {
        long long d1x = xs[i] - xs[i - 1], d1y = ys[i] - ys[i - 1];
        long long d2x = xs[i + 1] - xs[i], d2y = ys[i + 1] - ys[i];
        if (d1x * d2y - d1y * d2x != 0) {
            ++turns;
        }
    }
    int result = turns;
    (void)result;
}

void count_character_occurrences_map() {
    std::string text = "mississippi river";
    int freq[256] = {0};
    for (unsigned char c : text) ++freq[c];
    char most = 0;
    int most_count = 0, distinct = 0;
    for (int c = 0; c < 256; ++c) {
        if (freq[c] > 0) ++distinct;
        if (freq[c] > most_count) { most_count = freq[c]; most = static_cast<char>(c); }
    }
    (void)most;
    (void)most_count;
    (void)distinct;
}

void locate_lowest_set_bit() {
    unsigned int value = 0x5C800u;
    unsigned int isolated = value & (0u - value);
    int index = 0;
    while (isolated > 1u) {
        isolated >>= 1;
        ++index;
    }
    int result = value == 0u ? -1 : index;
    (void)result;
}

void count_grid_neighbors_occupied() {
    int grid[4][4] = {{0, 1, 0, 0}, {1, 1, 0, 1}, {0, 0, 1, 0}, {1, 0, 1, 1}};
    int row = 1, col = 1;
    int neighbors = 0;
    for (int dr = -1; dr <= 1; ++dr) {
        for (int dc = -1; dc <= 1; ++dc) {
            if (dr == 0 && dc == 0) continue;
            int r = row + dr, c = col + dc;
            if (r >= 0 && r < 4 && c >= 0 && c < 4) {
                neighbors += grid[r][c];
            }
        }
    }
    int result = neighbors;
    (void)result;
}

void test_point_on_segment() {
    long long ax = 1, ay = 1, bx = 7, by = 4;
    long long queries[3][2] = {{3, 2}, {5, 3}, {9, 5}};
    int on_segment = 0;
    for (int q = 0; q < 3; ++q) {
        long long px = queries[q][0], py = queries[q][1];
        long long cross = (bx - ax) * (py - ay) - (by - ay) * (px - ax);
        bool within = px >= (ax < bx ? ax : bx) && px <= (ax > bx ? ax : bx) &&
                      py >= (ay < by ? ay : by) && py <= (ay > by ? ay : by);
        if (cross == 0 && within) {
            ++on_segment;
        }
    }
    int result = on_segment;
    (void)result;
}

void sort_with_heap_sort() {
    std::vector<int> arr = {12, 11, 13, 5, 6, 7, 1};
    int n = static_cast<int>(arr.size());
    auto sift = [&](int size, int root) {
        while (true) {
            int largest = root, l = 2 * root + 1, r = 2 * root + 2;
            if (l < size && arr[l] > arr[largest]) largest = l;
            if (r < size && arr[r] > arr[largest]) largest = r;
            if (largest == root) return;
            std::swap(arr[root], arr[largest]);
            root = largest;
        }
    };
    for (int i = n / 2 - 1; i >= 0; --i) sift(n, i);
    for (int end = n - 1; end > 0; --end) { std::swap(arr[0], arr[end]); sift(end, 0); }
    int inversions_like = 0;
    for (int i = 1; i < n; ++i) if (arr[i - 1] <= arr[i]) inversions_like++;
    int result = inversions_like * 100 + arr[0] + arr[n - 1];
    (void)result;
}

void simulate_parking_stack_lot() {
    const int slots = 3;
    std::string events = "ABcCdDAEFEGfHH";
    std::vector<char> parked;
    std::vector<char> waiting;
    int turned_away = 0;
    for (char car : events) {
        if (car >= 'a') {
            char upper = static_cast<char>(car - 'a' + 'A');
            for (std::size_t i = 0; i < parked.size(); ++i) if (parked[i] == upper) parked.erase(parked.begin() + static_cast<long>(i));
            if (!waiting.empty() && static_cast<int>(parked.size()) < slots) { parked.push_back(waiting.front()); waiting.erase(waiting.begin()); }
        } else if (static_cast<int>(parked.size()) < slots) parked.push_back(car);
        else if (waiting.size() < 2) waiting.push_back(car);
        else turned_away++;
    }
    int result = turned_away * 100 + static_cast<int>(parked.size()) * 10 + static_cast<int>(waiting.size());
    (void)result;
}

void collect_distinct_prime_factors() {
    int value = 970200;
    std::string listing;
    for (int p = 2; p * p <= value; ++p) {
        if (value % p != 0) continue;
        listing += std::to_string(p) + " ";
        while (value % p == 0) value /= p;
    }
    if (value > 1) listing += std::to_string(value);
    (void)listing;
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

void reveal_minesweeper_click() {
    std::vector<std::string> board = {"EEEEE", "EEMEE", "EEEEE", "MEEEE", "EEEEE"};
    int rows = 5, cols = 5, revealed = 0;
    std::vector<std::pair<int, int>> stack = {{0, 0}};
    while (!stack.empty()) {
        auto [r, c] = stack.back();
        stack.pop_back();
        if (r < 0 || c < 0 || r >= rows || c >= cols || board[r][c] != 'E') continue;
        int mines = 0;
        for (int dr = -1; dr <= 1; ++dr)
            for (int dc = -1; dc <= 1; ++dc) {
                int nr = r + dr, nc = c + dc;
                if (nr >= 0 && nc >= 0 && nr < rows && nc < cols && board[nr][nc] == 'M') mines++;
            }
        board[r][c] = static_cast<char>('0' + mines);
        revealed++;
        if (mines == 0)
            for (int dr = -1; dr <= 1; ++dr) for (int dc = -1; dc <= 1; ++dc) stack.push_back({r + dr, c + dc});
    }
    int result = revealed;
    (void)result;
}

void count_runs_above_mean() {
    std::vector<double> series = {1, 5, 6, 2, 3, 7, 8, 9, 1, 4};
    double mean = 0.0;
    for (double s : series) mean += s;
    mean /= static_cast<double>(series.size());
    int runs = 0;
    bool in_run = false;
    for (double s : series) {
        if (s > mean && !in_run) ++runs;
        in_run = s > mean;
    }
    (void)runs;
}

void count_enclosed_regions() {
    std::vector<std::string> board = {"XXXX", "XOOX", "XXOX", "XOXX", "XXXX"};
    int rows = static_cast<int>(board.size()), cols = static_cast<int>(board[0].size());
    std::vector<std::pair<int, int>> stack;
    for (int r = 0; r < rows; ++r) { stack.push_back({r, 0}); stack.push_back({r, cols - 1}); }
    for (int c = 0; c < cols; ++c) { stack.push_back({0, c}); stack.push_back({rows - 1, c}); }
    while (!stack.empty()) {
        auto [r, c] = stack.back();
        stack.pop_back();
        if (r < 0 || c < 0 || r >= rows || c >= cols || board[r][c] != 'O') continue;
        board[r][c] = 'E';
        stack.push_back({r + 1, c}); stack.push_back({r - 1, c}); stack.push_back({r, c + 1}); stack.push_back({r, c - 1});
    }
    int captured = 0;
    for (const std::string& row : board) for (char ch : row) if (ch == 'O') captured++;
    int result = captured;
    (void)result;
}
