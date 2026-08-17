#include<bits/stdc++.h>
#include<cstdio>
#include<cassert>
#include<cmath>
#include<limits>
#include<vector>
#include<tuple>
#include<random>
#include<unordered_set>
#include<utility>

using namespace std;
using DistanceGrid = vector<vector<double>>;
using PenaltyMatrix = vector<vector<int>>;

struct Client{
    int load;
    double coord_x;
    double coord_y;
};

struct Location{
    int id;
    int prev;
    int next;
};

using Path = vector<Location>;

struct Transport{
    int max_capacity;
    int free_capacity;
    Path path;
    int id;

    Transport(): max_capacity(0), free_capacity(0), path(), id(-1) {}
};

auto parse_data() {
    int num_clients;
    int num_vehicles;
    int vehicle_capacity;

    cout << "Enter number of clients, vehicles, and vehicle capacity: "<<endl;
    cin >> num_clients >> num_vehicles >> vehicle_capacity;

    vector<Client> clients(num_clients);

    cout << "Enter client load and coordinates (x, y) for each client:" << endl;
    for (auto &client : clients) {
        cin >> client.load >> client.coord_x >> client.coord_y;
    }

    vector<Transport> transports;

    for (int i = 0; i < num_vehicles; ++i) {
        Transport transport;
        transport.max_capacity = vehicle_capacity;
        transport.free_capacity = vehicle_capacity;
        transport.id = i;

        transports.push_back(transport);
    }

    return make_tuple(clients, transports);
}

auto create_distance_grid(const vector<Client> & clients){
    auto square = [](auto val) { return val * val; };
    auto dist = [square](auto & client1, auto & client2) { return sqrt(square(client1.coord_x - client2.coord_x) + square(client1.coord_y - client2.coord_y)); };

    auto dist_grid = DistanceGrid(clients.size(), vector<double>(clients.size()));
    for(auto i = 0; i < clients.size(); ++i){
        for(auto j = 0; j < clients.size(); ++j){
            dist_grid[i][j] = dist(clients[i], clients[j]);
        }
    }
    return dist_grid;
}

auto fix_path(Transport & transport, const DistanceGrid & dist_grid){
    auto & path = transport.path;
    for(auto i = 0; i < path.size(); ++i){
        path[i].prev = path[(i + path.size() - 1) % path.size()].id;
        path[i].next = path[(i + path.size() + 1) % path.size()].id;
    }
}

auto initialize_paths(const vector<Client> & clients, vector<Transport> & transports, const DistanceGrid & dist_grid){
    auto remaining_clients = unordered_set<int>();
    for(auto i = 1; i < clients.size(); ++i){
        remaining_clients.insert(i);
    }

    for(auto & transport : transports){
        transport.path = Path{ {0, 0, 0} };
    }

    auto vehicle_id = 0;
    while(!remaining_clients.empty()){
        while(true){
            auto max_load = numeric_limits<int>::min();
            auto client_with_max_load = -1;

            for(auto i = 1; i < clients.size(); ++i){
                if(remaining_clients.find(i) == remaining_clients.end()) continue;
                if(max_load < clients[i].load && clients[i].load <= transports[vehicle_id].free_capacity){
                    max_load = clients[i].load;
                    client_with_max_load = i;
                }
            }

            if(client_with_max_load == -1) break;

            transports[vehicle_id].free_capacity -= max_load;
            transports[vehicle_id].path.push_back({client_with_max_load, -1, -1});
            remaining_clients.erase(client_with_max_load);
        }
        vehicle_id += 1;
    }

    for(auto & transport : transports){
        fix_path(transport, dist_grid);
    }
}

auto calculate_transport_cost(const Transport & transport, const DistanceGrid & dist_grid){
    auto total_cost = 0.0;
    for(auto loc : transport.path){
        total_cost += dist_grid[loc.id][loc.next];
    }
    return total_cost;
}

auto calculate_total_cost(vector<Transport> & transports, const DistanceGrid & dist_grid){
    auto total_cost = 0.0;
    for(auto & transport : transports){
        total_cost += calculate_transport_cost(transport, dist_grid);
    }
    return total_cost;
}

auto calculate_augmented_transport_cost(const Transport & transport, const DistanceGrid & dist_grid, double multiplier, const PenaltyMatrix & penalty_matrix){
    auto augmented_cost = 0.0;
    for(auto loc : transport.path){
        augmented_cost += dist_grid[loc.id][loc.next] + multiplier * penalty_matrix[loc.id][loc.next];
    }
    return augmented_cost;
}

auto calculate_total_augmented_cost(vector<Transport> & transports, const DistanceGrid & dist_grid, double multiplier, const PenaltyMatrix & penalty_matrix){
    auto total_augmented_cost = 0.0;
    for(auto & transport : transports){
        total_augmented_cost += calculate_augmented_transport_cost(transport, dist_grid, multiplier, penalty_matrix);
    }
    return total_augmented_cost;
}

auto increment_penalty(PenaltyMatrix & penalty_matrix, int i, int j){
    penalty_matrix[i][j] += 1;
    penalty_matrix[j][i] += 1;
}

auto save_output(const char * filename, double total_cost, const vector<Transport> & transports){
    auto f = fopen(filename, "w");
    fprintf(f, "%lf %d\n", total_cost, 0);
    for(auto & transport : transports){
        for(auto loc : transport.path){
            fprintf(f, "%d ", loc.id);
        }
        fprintf(f, "0\n");
    }

    fclose(f);
}

auto initialize_multiplier(double total_cost, const vector<Transport> & transports, double factor){
    auto total_edges = 0;
    for(auto & transport : transports){
        if(transport.free_capacity == transport.max_capacity) continue;
        total_edges += transport.path.size();
    }
    return factor * total_cost / total_edges;
}

auto remove_location(Transport & transport, int loc_index, const DistanceGrid & dist_grid, const vector<Client> & clients){
    auto & path = transport.path;
    transport.free_capacity += clients[path[loc_index].id].load;
    for(auto i = loc_index + 1; i < path.size(); ++i){
        path[i - 1] = path[i];
    }

    path.pop_back();
    fix_path(transport, dist_grid);
}

auto insert_location(Transport & transport, int client_index, int loc_pos, const DistanceGrid & dist_grid, const vector<Client> & clients){
    auto & path = transport.path;
    transport.free_capacity -= clients[client_index].load;
    path.push_back({-1, -1, -1});
    for(auto i = path.size() - 2; i > loc_pos; --i){
        path[i + 1] = path[i];
    }

    path[loc_pos + 1] = Location{client_index, -1, -1};
    fix_path(transport, dist_grid);
}

auto relocate_neighbor(const vector<Transport>& fleets, const vector<Client>& clients, const Matrix& dist_matrix, const Adjustment& adj, double factor) {
    auto max_adj_gain = -numeric_limits<double>::infinity();
    auto max_saving = -numeric_limits<double>::infinity();
    auto best_new_route_a = Transport();
    auto best_new_route_b = Transport();
    auto relocate_possible = false;

    for(auto & route_a : fleets){
        for(auto & route_b : fleets) {
            if(route_a.id == route_b.id) continue;

            auto & path_a = route_a.path;
            auto & path_b = route_b.path;

            for(auto idx_a = 1; idx_a < path_a.size(); ++idx_a) {
                auto client_idx = path_a[idx_a].id;
                auto & client = clients[client_idx];

                if(client.need > route_b.remain) continue;

                for(auto idx_b = 0; idx_b < path_b.size(); ++idx_b) {
                    auto new_route_a = route_a;
                    auto new_route_b = route_b;

                    add_client(new_route_b, client_idx, idx_b, dist_matrix, clients);
                    remove_client(new_route_a, idx_a, dist_matrix, clients);

                    auto old_adj_cost = get_adj_route_cost(route_a, dist_matrix, factor, adj) +
                                        get_adj_route_cost(route_b, dist_matrix, factor, adj);

                    auto new_adj_cost = get_adj_route_cost(new_route_a, dist_matrix, factor, adj) +
                                        get_adj_route_cost(new_route_b, dist_matrix, factor, adj);

                    auto adj_gain = old_adj_cost - new_adj_cost;

                    if(max_adj_gain >= adj_gain) continue;

                    auto old_cost = get_route_cost(route_a, dist_matrix) +
                                    get_route_cost(route_b, dist_matrix);

                    auto new_cost = get_route_cost(new_route_a, dist_matrix) +
                                    get_route_cost(new_route_b, dist_matrix);

                    auto saving = old_cost - new_cost;

                    max_adj_gain = adj_gain;
                    max_saving = saving;
                    best_new_route_a = move(new_route_a);
                    best_new_route_b = move(new_route_b);
                    relocate_possible = true;
                }
            }
        }
    }

    if(max_adj_gain < 1e-6) {
        max_adj_gain = -numeric_limits<double>::infinity();
        max_saving = -numeric_limits<double>::infinity();
        best_new_route_a = Transport();
        best_new_route_b = Transport();
        relocate_possible = false;
    }

    return make_tuple(max_adj_gain, max_saving, best_new_route_a, best_new_route_b, relocate_possible);
}

auto exchange_neighbor(const vector<Route> & fleets, const vector<Client> & clients, 
                const Matrix & dist_matrix, const Adjustment & adj, double factor)
{
    auto max_adj_gain = -numeric_limits<double>::infinity();
    auto max_saving = -numeric_limits<double>::infinity();
    auto best_new_route_a = Transport();
    auto best_new_route_b = Transport();
    auto exchange_possible = false;

    for(auto & route_a : fleets) {
        for(auto & route_b : fleets) {
            if(route_a.id == route_b.id) continue;

            auto & path_a = route_a.path;
            auto & path_b = route_b.path;

            for(auto idx_a = 1; idx_a < path_a.size(); ++idx_a) {
                for(auto idx_b = 1; idx_b < path_b.size(); ++idx_b) {
                    auto & client_a = clients[path_a[idx_a].id];
                    auto & client_b = clients[path_b[idx_b].id];

                    if(route_a.remain + client_a.need < client_b.need) continue;
                    if(route_b.remain + client_b.need < client_a.need) continue;

                    auto new_route_a = route_a;
                    auto new_route_b = route_b;

                    new_route_a.remain += client_a.need - client_b.need;
                    new_route_b.remain += client_b.need - client_a.need;

                    swap(new_route_a.path[idx_a], new_route_b.path[idx_b]);
                    update_path(new_route_a, dist_matrix);
                    update_path(new_route_b, dist_matrix);

                    auto old_adj_cost = get_adj_route_cost(route_a, dist_matrix, factor, adj) +
                                        get_adj_route_cost(route_b, dist_matrix, factor, adj);

                    auto new_adj_cost = get_adj_route_cost(new_route_a, dist_matrix, factor, adj) +
                                        get_adj_route_cost(new_route_b, dist_matrix, factor, adj);

                    auto adj_gain = old_adj_cost - new_adj_cost;

                    if(max_adj_gain >= adj_gain) continue;

                    auto old_cost = get_route_cost(route_a, dist_matrix) +
                                    get_route_cost(route_b, dist_matrix);

                    auto new_cost = get_route_cost(new_route_a, dist_matrix) +
                                    get_route_cost(new_route_b, dist_matrix);

                    auto saving = old_cost - new_cost;

                    max_adj_gain = adj_gain;
                    max_saving = saving;
                    best_new_route_a = move(new_route_a);
                    best_new_route_b = move(new_route_b);
                    exchange_possible = true;
                }
            }
        }
    }

    if(max_adj_gain < 1e-6) {
        max_adj_gain = -numeric_limits<double>::infinity();
        max_saving = -numeric_limits<double>::infinity();
        best_new_route_a = Transport();
        best_new_route_b = Transport();
        exchange_possible = false;
    }

    return make_tuple(max_adj_gain, max_saving, best_new_route_a, best_new_route_b, exchange_possible);
}

auto two_opt_neighbor(const vector<Transport> & fleets, const vector<Client> & clients, 
                const Matrix & dist_matrix, const Adjustment & adj, double factor)
{
    auto max_adj_gain = -numeric_limits<double>::infinity();
    auto max_saving = -numeric_limits<double>::infinity();
    auto best_new_route = Transport();
    auto opt_possible = false;

    for(auto & route : fleets) {
        auto & path = route.path;

        for(auto p1 = 0; p1 < path.size(); ++p1) {
            auto p2 = (p1 + 1) % path.size();

            for(auto p3 = 0; p3 < path.size(); ++p3) {
                auto p4 = (p3 + 1) % path.size();

                if(p1 == p3 || p1 == p4 || p2 == p3 || p2 == p4) continue;

                auto new_route = route;
                auto & new_path = new_route.path;
                new_path.clear();

                new_path.push_back(path[p1]);
                for(auto p = p3; p != p1; p = (p + path.size() - 1) % path.size()) {
                    new_path.push_back(path[p]);
                }

                for(auto p = p4; p != p1; p = (p + 1) % path.size()) {
                    new_path.push_back(path[p]);
                }

                auto t = 0;
                for(; t < new_path.size(); ++t) {
                    if(new_path[t].id == 0) break;
                }

                auto adjusted_new_path = RoutePath();
                for(auto i = 0; i < new_path.size(); ++i) {
                    adjusted_new_path.push_back(new_path[t]);
                    t = (t + 1) % new_path.size();
                }

                new_path = adjusted_new_path;

                update_path(new_route, dist_matrix);

                auto old_adj_cost = get_adj_route_cost(route, dist_matrix, factor, adj);
                auto new_adj_cost = get_adj_route_cost(new_route, dist_matrix, factor, adj);

                auto adj_gain = old_adj_cost - new_adj_cost;

                if(max_adj_gain >= adj_gain) continue;

                auto old_cost = get_route_cost(route, dist_matrix);
                auto new_cost = get_route_cost(new_route, dist_matrix);

                auto saving = old_cost - new_cost;

                max_adj_gain = adj_gain;
                max_saving = saving;
                best_new_route = move(new_route);
                opt_possible = true;
            }
        }
    }

    if(max_adj_gain < 1e-6) {
        max_adj_gain = -numeric_limits<double>::infinity();
        max_saving = -numeric_limits<double>::infinity();
        best_new_route = Route();
        opt_possible = false;
    }

    return make_tuple(max_adj_gain, max_saving, best_new_route, opt_possible);
}

auto cross_route_exchange(const vector<Vehicle> & fleet, const vector<Customer> & clients, 
                const DistanceMatrix & dist_matrix, const Penalty & penalties, double lambda) {
    auto best_augmented_cost_improvement = -numeric_limits<double>::infinity();
    auto best_cost_improvement = -numeric_limits<double>::infinity();
    auto optimal_vehicle_a = Vehicle();
    auto optimal_vehicle_b = Vehicle();
    auto is_cross_feasible = false;

    for(auto & vehicle_from : fleet) {
        for(auto & vehicle_to : fleet) {
            if(vehicle_from.index == vehicle_to.index) continue;

            auto & route_from = vehicle_from.tour;
            auto & route_to = vehicle_to.tour;

            for(auto index_from = 0; index_from < route_from.size(); ++index_from) {
                for(auto index_to = 0; index_to < route_to.size(); ++index_to) {
                    auto demand_from = 0;
                    
                    for(auto i = index_from + 1; i < route_from.size(); ++i) {
                        demand_from += clients[route_from[i].index].demand;
                    }   

                    auto demand_to = 0;
                    
                    for(auto i = index_to + 1; i < route_to.size(); ++i) {
                        demand_to += clients[route_to[i].index].demand;
                    }

                    if(vehicle_from.available + demand_from < demand_to) continue;
                    if(vehicle_to.available + demand_to < demand_from) continue;

                    auto new_vehicle_from = vehicle_from;
                    auto new_vehicle_to = vehicle_to;

                    auto & new_route_from = new_vehicle_from.tour;
                    auto & new_route_to = new_vehicle_to.tour;

                    new_vehicle_from.available += demand_from - demand_to;
                    new_vehicle_to.available += demand_to - demand_from;

                    new_route_from.resize(index_from + 1);
                    new_route_to.resize(index_to + 1);

                    for(auto i = index_to + 1; i < route_to.size(); ++i){
                        new_route_from.push_back(route_to[i]);
                    }   

                    for(auto i = index_from + 1; i < route_from.size(); ++i){
                        new_route_to.push_back(route_from[i]);
                    }

                    adjust_route(new_vehicle_from, dist_matrix);
                    adjust_route(new_vehicle_to, dist_matrix);

                    auto prev_augmented_cost = calculate_vehicle_augmented_cost(vehicle_from, dist_matrix, lambda, penalties) +
                                               calculate_vehicle_augmented_cost(vehicle_to, dist_matrix, lambda, penalties);

                    auto new_augmented_cost = calculate_vehicle_augmented_cost(new_vehicle_from, dist_matrix, lambda, penalties) +
                                              calculate_vehicle_augmented_cost(new_vehicle_to, dist_matrix, lambda, penalties);

                    auto augmented_cost_improvement = prev_augmented_cost - new_augmented_cost;

                    if(best_augmented_cost_improvement >= augmented_cost_improvement) continue;

                    auto previous_cost = calculate_vehicle_cost(vehicle_from, dist_matrix) + calculate_vehicle_cost(vehicle_to, dist_matrix);

                    auto new_cost = calculate_vehicle_cost(new_vehicle_from, dist_matrix) + calculate_vehicle_cost(new_vehicle_to, dist_matrix);

                    auto cost_improvement = previous_cost - new_cost;

                    best_augmented_cost_improvement = augmented_cost_improvement;
                    best_cost_improvement = cost_improvement;
                    optimal_vehicle_a = move(new_vehicle_from);
                    optimal_vehicle_b = move(new_vehicle_to);
                    is_cross_feasible = true;
                }
            }
        }
    }

    if(best_augmented_cost_improvement < 1e-6){
        best_augmented_cost_improvement = -numeric_limits<double>::infinity();
        best_cost_improvement = -numeric_limits<double>::infinity();
        optimal_vehicle_a = Vehicle();
        optimal_vehicle_b = Vehicle();
        is_cross_feasible = false;
    }

    return make_tuple(best_augmented_cost_improvement, best_cost_improvement, optimal_vehicle_a, optimal_vehicle_b, is_cross_feasible);
}

auto apply_penalty(Penalty & penalties, const vector<Vehicle> & fleet, const DistanceMatrix & dist_matrix, double lambda, double & augmented_cost) {
    auto max_utilization = -numeric_limits<double>::infinity();
    auto critical_edges = vector<tuple<int, int>>();

    for(auto & vehicle : fleet) {
        auto & route = vehicle.tour;

        for(auto node : route) {
            auto i = node.index;
            auto j = node.out;
            auto utilization = dist_matrix[i][j] / (1 + penalties[i][j]);

            if(max_utilization < utilization){
                max_utilization = utilization;
                critical_edges.clear();
                critical_edges.push_back(make_tuple(i, j));
            }
            else if(max_utilization == utilization){
                critical_edges.push_back(make_tuple(i, j));
            }
        }
    }

    for(auto edge : critical_edges){
        auto [i, j] = edge;
        increase_penalty(penalties, i, j);
        augmented_cost += lambda;
    }
}

auto optimization_search(const vector<Customer> & clients, vector<Vehicle> & fleet){
    auto dist_matrix = initialize_distance_matrix(clients);
    auto penalties = Penalty(dist_matrix.size(), vector<int>(dist_matrix.size(), 0));

    initialize_routes(clients, fleet, dist_matrix);

    auto lambda = 0.0;
    auto alpha = 0.1;
    auto total_cost = calculate_total_cost(fleet, dist_matrix);
    auto augmented_cost = calculate_augmented_cost(fleet, dist_matrix, lambda, penalties);
    auto best_cost = total_cost;
    auto optimal_fleet = fleet;

    auto max_steps = 10000;
    for(auto step = 0; step < max_steps; ++step){
        printf("[Step %8d/%8d] [Lambda %lf] [Cost %lf] [Augmented Cost %lf] [Best Cost %lf]\n", 
                step + 1, max_steps, lambda, total_cost, augmented_cost, best_cost);

        auto [relocate_gain, relocate_cost, relocate_new_a, relocate_new_b, relocate_valid] = 
                relocate_node(fleet, clients, dist_matrix, penalties, lambda);

        auto [exchange_gain, exchange_cost, exchange_new_a, exchange_new_b, exchange_valid] = 
                exchange_nodes(fleet, clients, dist_matrix, penalties, lambda);

        auto [two_opt_gain, two_opt_cost, two_opt_vehicle, two_opt_valid] =
                perform_two_opt(fleet, clients, dist_matrix, penalties, lambda);

        auto [cross_gain, cross_cost, cross_new_a, cross_new_b, cross_valid] =
                cross_route_exchange(fleet, clients, dist_matrix, penalties, lambda);

        if(!relocate_valid && !exchange_valid && !two_opt_valid && !cross_valid){
            if(lambda == 0.0) lambda = calculate_initial_lambda(total_cost, fleet, alpha);
            apply_penalty(penalties, fleet, dist_matrix, lambda, augmented_cost);
        }
        else if(relocate_gain >= exchange_gain && relocate_gain >= two_opt_gain && relocate_gain >= cross_gain){
            augmented_cost -= relocate_gain;
            total_cost -= relocate_cost;

            fleet[relocate_new_a.index] = move(relocate_new_a);
            fleet[relocate_new_b.index] = move(relocate_new_b);
        }
        else if(exchange_gain >= relocate_gain && exchange_gain >= two_opt_gain && exchange_gain >= cross_gain){
            augmented_cost -= exchange_gain;
            total_cost -= exchange_cost;

            fleet[exchange_new_a.index] = move(exchange_new_a);
            fleet[exchange_new_b.index] = move(exchange_new_b);
        }
        else if(two_opt_gain >= relocate_gain && two_opt_gain >= exchange_gain && two_opt_gain >= cross_gain){
            augmented_cost -= two_opt_gain;
            total_cost -= two_opt_cost;

            fleet[two_opt_vehicle.index] = move(two_opt_vehicle);
        }
        else {
            augmented_cost -= cross_gain;
            total_cost -= cross_cost;

            fleet[cross_new_a.index] = move(cross_new_a);
            fleet[cross_new_b.index] = move(cross_new_b);
        }

        if(best_cost > total_cost){
            best_cost = total_cost;
            optimal_fleet = fleet;
            save_solution("cpp_output.txt", best_cost, optimal_fleet);
        }
    }

    save_solution("cpp_output.txt", best_cost, optimal_fleet);
}

int main() {
    auto [clients, fleet] = load_data();
    optimization_search(clients, fleet);
    
    return 0;
}