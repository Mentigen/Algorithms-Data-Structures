#include <iostream>
#include <vector>
#include <queue>

const long long MAX_VAL = 2000000000;

void fast_io() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);
}

struct ConnectionData {
    int target;
    int flow_limit;
    int weight;
    int edge_number;
};

int main() {
    fast_io();
    
    int n_employees, n_devices, n_links;
    std::cin >> n_employees 
             >> n_devices 
             >> n_links;
    
    const int vertices = n_employees + n_devices + 2;
    const int start_vertex = n_employees + n_devices;
    const int end_vertex = start_vertex + 1;
    
    auto employee_efficiency = std::vector<int>(n_employees);
    auto device_efficiency = std::vector<int>(n_devices);
    auto network = std::vector<std::vector<ConnectionData>>(vertices);
    
    for (auto i = 0; i < n_employees; ++i) 
    {
        std::cin >> employee_efficiency[i];
        network[start_vertex].push_back({i, 1, 0, 0});
        network[i].push_back({start_vertex, 0, 0, 0});
    }
    
    for (int i = 0; i < n_devices; ++i) {
        std::cin >> device_efficiency[i];
        network[end_vertex].push_back({n_employees + i, 0, 0, 0});
        network[n_employees + i].push_back({end_vertex, 1, 0, 0});
    }

    for (int i = 0; i < n_links; ++i) {
        int from, to;
        std::cin >> from >> to;
        --from;
        --to;
        int cost = -(employee_efficiency[from] + device_efficiency[to]);
        network[from].push_back({n_employees + to, 1, cost, i + 1});
        network[n_employees + to].push_back({from, 0, -cost, i + 1});
    }

    int total_cost = 0;
    std::vector<int> parent(vertices);
    std::vector<int> distances(vertices);

    while (true) {
        std::fill(distances.begin(), distances.end(), MAX_VAL);
        distances[start_vertex] = 0;

        std::vector<std::pair<int, int>> queue;
        queue.push_back({0, start_vertex});

        while (!queue.empty()) {
            int current_node = queue.back().second;
            queue.pop_back();

            for (ConnectionData& edge : network[current_node]) {
                if (edge.flow_limit > 0 && distances[current_node] + edge.weight < distances[edge.target]) {
                    distances[edge.target] = distances[current_node] + edge.weight;
                    parent[edge.target] = current_node;
                    if (edge.target != end_vertex) {
                        queue.push_back({distances[edge.target], edge.target});
                    }
                }
            }
        }

        if (distances[end_vertex] >= 0) break;

        int flow = MAX_VAL;
        for (int current = end_vertex; current != start_vertex; current = parent[current]) {
            for (const ConnectionData& edge : network[parent[current]]) {
                if (edge.target == current) {
                    flow = std::min(flow, edge.flow_limit);
                    break;
                }
            }
        }

        total_cost -= distances[end_vertex];

        for (int current = end_vertex; current != start_vertex; current = parent[current]) {
            for (ConnectionData& edge : network[parent[current]]) {
                if (edge.target == current) {
                    edge.flow_limit -= flow;
                    for (ConnectionData& reverse_edge : network[current]) {
                        if (reverse_edge.target == parent[current]) {
                            reverse_edge.flow_limit += flow;
                            break;
                        }
                    }
                    break;
                }
            }
        }
    }

    std::cout << total_cost << '\n';

    std::vector<int> result_edges;
    int discovered_matches = 0;
    
    for (int worker_idx = 0; worker_idx < n_employees; ++worker_idx) {
        auto& connections = network[worker_idx];
        for (size_t j = 0; j < connections.size(); ++j) {
            const auto& conn = connections[j];
            int machine_idx = conn.target;
            
            if (conn.flow_limit == 0 && 
                machine_idx >= n_employees && 
                machine_idx < start_vertex) {
                result_edges.push_back(conn.edge_number);
                ++discovered_matches;
            }
        }
    }

    std::cout << discovered_matches << '\n';
    for (size_t i = 0; i < result_edges.size(); ++i) {
        std::cout << result_edges[i];
        if (i < result_edges.size() - 1) std::cout << ' ';
    }
    std::cout << '\n';

    return 0;
}