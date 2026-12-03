#include <algorithm>
#include <cassert>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <map>
#include <queue>
#include <random>
#include <set>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

/**
 * Colors n distinct 2D points using 'B' or 'W' via Iterative Improvement
 * (Alternating-Chain BFS on the bipartite graph of distinct X and Y lines)
 * such that |count(B) - count(W)| <= 1 on every active horizontal/vertical line.
 */
std::vector<char> colorPoints(int n, const std::vector<std::pair<int, int>> &points)
{
    if (n <= 0)
    {
        return {};
    }
    assert(static_cast<int>(points.size()) == n);
    if (n == 1)
    {
        return {'B'};
    }

    // 1. Independent coordinate compression: X -> [0, nx - 1], Y -> [nx, nx + ny - 1]
    std::vector<int> xs(n), ys(n);
    for (int i = 0; i < n; ++i)
    {
        xs[i] = points[i].first;
        ys[i] = points[i].second;
    }
    std::sort(xs.begin(), xs.end());
    xs.erase(std::unique(xs.begin(), xs.end()), xs.end());

    std::sort(ys.begin(), ys.end());
    ys.erase(std::unique(ys.begin(), ys.end()), ys.end());

    const int nx = static_cast<int>(xs.size());
    const int ny = static_cast<int>(ys.size());
    const int V = nx + ny;

    // 2. Build bipartite graph: vertices = X/Y lines, edges = points
    struct Edge
    {
        int to;
        int point_id;
    };
    std::vector<std::vector<Edge>> adj(V);
    std::vector<int> diff(V, 0);      // diff[u] = count(B) - count(W) on line u
    std::vector<char> colors(n, 'B'); // Initial state: all points colored 'B'

    for (int i = 0; i < n; ++i)
    {
        const int ux = static_cast<int>(
            std::lower_bound(xs.begin(), xs.end(), points[i].first) - xs.begin());
        const int vy = nx + static_cast<int>(
                                std::lower_bound(ys.begin(), ys.end(), points[i].second) - ys.begin());
        adj[ux].push_back({vy, i});
        adj[vy].push_back({ux, i});
        ++diff[ux];
        ++diff[vy];
    }

    // 3. Iterative Improvement via Alternating-Chain BFS
    // Since all lines start with diff >= 0 and stopping endpoints never drop below -1,
    // violations are always diff[v] >= 2, and once |diff[v]| <= 1 it stays valid forever.
    std::vector<int> vis(V, 0);
    std::vector<int> layer(V, 0); // 0 = even layer (exit via 'B'), 1 = odd layer (exit via 'W')
    std::vector<int> parent_v(V, -1);
    std::vector<int> parent_pt(V, -1);
    int token = 0;

    for (int v = 0; v < V; ++v)
    {
        while (diff[v] >= 2)
        {
            ++token;
            std::queue<int> q;
            vis[v] = token;
            layer[v] = 0;
            parent_v[v] = -1;
            parent_pt[v] = -1;
            q.push(v);

            int end_vertex = -1;
            while (!q.empty() && end_vertex == -1)
            {
                const int u = q.front();
                q.pop();
                const char needed_color = (layer[u] == 0) ? 'B' : 'W';

                for (const Edge &e : adj[u])
                {
                    if (colors[e.point_id] != needed_color)
                    {
                        continue;
                    }
                    const int w = e.to;
                    if (vis[w] == token)
                    {
                        continue;
                    }

                    vis[w] = token;
                    layer[w] = layer[u] ^ 1;
                    parent_v[w] = u;
                    parent_pt[w] = e.point_id;

                    if (needed_color == 'B')
                    {
                        if (diff[w] >= 1)
                        {
                            end_vertex = w;
                            break;
                        }
                    }
                    else
                    {
                        if (diff[w] <= -1)
                        {
                            end_vertex = w;
                            break;
                        }
                    }
                    q.push(w);
                }
            }

            // Guaranteed by bipartite balance invariant whenever diff[v] >= 2
            assert(end_vertex != -1);

            // Flip every point along the discovered alternating chain
            int cur = end_vertex;
            while (cur != v)
            {
                const int u = parent_v[cur];
                const int pid = parent_pt[cur];
                if (colors[pid] == 'B')
                {
                    colors[pid] = 'W';
                    diff[u] -= 2;
                    diff[cur] -= 2;
                }
                else
                {
                    colors[pid] = 'B';
                    diff[u] += 2;
                    diff[cur] += 2;
                }
                cur = u;
            }
        }
    }

    return colors;
}

/**
 * Verifies that colors has length n, contains only 'B'/'W', and satisfies
 * |count(B) - count(W)| <= 1 on every active vertical and horizontal line.
 */
bool verifyColoring(int n,
                    const std::vector<std::pair<int, int>> &points,
                    const std::vector<char> &colors,
                    std::string &report)
{
    std::ostringstream oss;

    if (n < 0 || points.size() != static_cast<std::size_t>(n))
    {
        oss << "Invalid input dimensions (n=" << n
            << ", points.size()=" << points.size() << ").";
        report = oss.str();
        return false;
    }
    if (colors.size() != static_cast<std::size_t>(n))
    {
        oss << "Output length mismatch (expected " << n
            << ", got " << colors.size() << ").";
        report = oss.str();
        return false;
    }

    std::map<int, std::pair<long long, long long>> x_counts;
    std::map<int, std::pair<long long, long long>> y_counts;

    for (int i = 0; i < n; ++i)
    {
        const char c = colors[i];
        if (c != 'B' && c != 'W')
        {
            oss << "Invalid color character at index " << i << ".";
            report = oss.str();
            return false;
        }
        auto &xc = x_counts[points[i].first];
        auto &yc = y_counts[points[i].second];
        if (c == 'B')
        {
            ++xc.first;
            ++yc.first;
        }
        else
        {
            ++xc.second;
            ++yc.second;
        }
    }

    bool ok = true;
    long long max_abs_diff = 0;
    long long violated_lines = 0;

    for (const auto &kv : x_counts)
    {
        const long long d = std::llabs(kv.second.first - kv.second.second);
        if (d > max_abs_diff)
        {
            max_abs_diff = d;
        }
        if (d > 1)
        {
            ok = false;
            ++violated_lines;
        }
    }
    for (const auto &kv : y_counts)
    {
        const long long d = std::llabs(kv.second.first - kv.second.second);
        if (d > max_abs_diff)
        {
            max_abs_diff = d;
        }
        if (d > 1)
        {
            ok = false;
            ++violated_lines;
        }
    }

    oss << "Summary: n=" << n
        << ", active_x_lines=" << x_counts.size()
        << ", active_y_lines=" << y_counts.size()
        << ", max_|B-W|=" << max_abs_diff
        << ", violated_lines=" << violated_lines;

    if (x_counts.size() + y_counts.size() <= 24)
    {
        oss << "\n  X-lines:";
        for (const auto &kv : x_counts)
        {
            oss << " [x=" << kv.first << ": B=" << kv.second.first
                << ", W=" << kv.second.second << "]";
        }
        oss << "\n  Y-lines:";
        for (const auto &kv : y_counts)
        {
            oss << " [y=" << kv.first << ": B=" << kv.second.first
                << ", W=" << kv.second.second << "]";
        }
    }

    report = oss.str();
    return ok;
}

static bool runTestCase(const std::string &label,
                        int n,
                        const std::vector<std::pair<int, int>> &points)
{
    std::cout << "=== " << label << " (n=" << n << ") ===\n";
    const std::vector<char> colors = colorPoints(n, points);

    if (n == 0)
    {
        std::cout << "Points: <empty>\nColors: <empty>\n";
    }
    else if (n <= 25)
    {
        for (int i = 0; i < n; ++i)
        {
            std::cout << "  [" << i << "] (" << points[i].first
                      << ", " << points[i].second << ") -> " << colors[i] << "\n";
        }
    }
    else
    {
        std::cout << "  (Large test: showing first 5 assignments)\n";
        for (int i = 0; i < 5; ++i)
        {
            std::cout << "  [" << i << "] (" << points[i].first
                      << ", " << points[i].second << ") -> " << colors[i] << "\n";
        }
    }

    std::string report;
    const bool ok = verifyColoring(n, points, colors, report);
    std::cout << report << "\n";
    std::cout << (ok ? "[PASS]" : "[FAIL]") << "\n\n";
    return ok;
}

static bool readPointsFromStream(std::istream &in,
                                 int &n,
                                 std::vector<std::pair<int, int>> &points)
{
    if (!(in >> n) || n < 0)
    {
        return false;
    }
    points.resize(static_cast<std::size_t>(n));
    for (int i = 0; i < n; ++i)
    {
        if (!(in >> points[i].first >> points[i].second))
        {
            return false;
        }
    }
    return true;
}

static int runBuiltInSuite()
{
    bool all_ok = true;

    // Case 0: Empty input (n = 0)
    all_ok &= runTestCase("Edge Case: Empty (n=0)", 0, {});

    // Case 1: Isolated & Extreme Coordinates (matches tests/task4_test1_edge.txt)
    all_ok &= runTestCase("Test 1: Edge & Isolated Points", 4, {{-1000000000, 1000000000}, {0, 0}, {42, -7}, {999999999, -999999999}});

    // Case 2: Normal Mixed Geometry with negative coords & overlapping x/y values
    // (matches tests/task4_test2_normal.txt)
    all_ok &= runTestCase("Test 2: Normal Mixed Geometry", 9, {{5, 1}, {2, 5}, {-3, 5}, {-3, 1}, {2, 1}, {5, -4}, {0, -4}, {0, 5}, {5, 5}});

    // Case 3: Adversarial 8-Point Trap (matches tests/task4_test3_trap.txt)
    all_ok &= runTestCase("Test 3: Adversarial 8-Point Trap", 8, {{0, 0}, {1, 0}, {0, 1}, {1, 1}, {2, 1}, {3, 1}, {2, 2}, {3, 2}});

    // Case 4: Dense 4x4 Grid (n = 16, exercises while(diff[v] >= 2) repeatedly)
    std::vector<std::pair<int, int>> grid4x4;
    for (int x = 0; x < 4; ++x)
    {
        for (int y = 0; y < 4; ++y)
        {
            grid4x4.emplace_back(x, y);
        }
    }
    all_ok &= runTestCase("Extra: Dense 4x4 Grid", 16, grid4x4);

    // Case 5: Randomized Dense Stress Test (n = 500 distinct points in [-25, 25]^2)
    std::mt19937 rng(42);
    std::uniform_int_distribution<int> coord_dist(-25, 25);
    std::set<std::pair<int, int>> uniq;
    while (uniq.size() < 500)
    {
        uniq.emplace(coord_dist(rng), coord_dist(rng));
    }
    std::vector<std::pair<int, int>> stress_pts(uniq.begin(), uniq.end());
    all_ok &= runTestCase("Stress Test: Randomized Dense n=500", 500, stress_pts);

    std::cout << "Overall Built-in Suite: " << (all_ok ? "[PASS]" : "[FAIL]") << "\n";
    return all_ok ? 0 : 1;
}

int main(int argc, char *argv[])
{
    if (argc == 1 || (argc == 2 && std::string(argv[1]) == "--run-all"))
    {
        return runBuiltInSuite();
    }

    if (argc == 2 && std::string(argv[1]) == "--stdin")
    {
        int n = 0;
        std::vector<std::pair<int, int>> points;
        if (!readPointsFromStream(std::cin, n, points))
        {
            std::cerr << "Error: Invalid input format from stdin.\n";
            return 1;
        }
        return runTestCase("Stdin Input", n, points) ? 0 : 1;
    }

    if (argc == 2)
    {
        const std::string filepath = argv[1];
        std::ifstream fin(filepath);
        if (!fin)
        {
            std::cerr << "Error: Could not open file '" << filepath << "'.\n";
            return 1;
        }
        int n = 0;
        std::vector<std::pair<int, int>> points;
        if (!readPointsFromStream(fin, n, points))
        {
            std::cerr << "Error: Invalid input format in '" << filepath << "'.\n";
            return 1;
        }
        return runTestCase("File: " + filepath, n, points) ? 0 : 1;
    }

    std::cerr << "Usage:\n"
              << "  " << argv[0] << " [--run-all]\n"
              << "  " << argv[0] << " <test_file.txt>\n"
              << "  " << argv[0] << " --stdin\n";
    return 1;
}