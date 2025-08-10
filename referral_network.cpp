#include "referral_network.h"

// Part 1: Core functionality

bool ReferralNetwork::addUser(const std::string& user) {
    if (graph.find(user) != graph.end()) {
        return false; // User already exists
    }
    graph[user] = std::unordered_set<std::string>();
    return true;
}

bool ReferralNetwork::addReferral(const std::string& referrer, const std::string& candidate) {
    // Constraint 1: No self-referrals
    if (referrer == candidate) {
        std::cerr << "Error: Self-referrals are not allowed." << std::endl;
        return false;
    }
    
    // Ensure both users exist in the graph
    if (graph.find(referrer) == graph.end()) {
        addUser(referrer);
    }
    if (graph.find(candidate) == graph.end()) {
        addUser(candidate);
    }
    
    // Constraint 2: Unique referrer - candidate can only be referred by one user
    if (referred_by.find(candidate) != referred_by.end()) {
        std::cerr << "Error: " << candidate << " has already been referred by " 
                  << referred_by[candidate] << std::endl;
        return false;
    }
    
    // Constraint 3: Acyclic graph - check if adding this edge would create a cycle
    if (hasCycle(referrer, candidate)) {
        std::cerr << "Error: Adding referral from " << referrer << " to " << candidate 
                  << " would create a cycle." << std::endl;
        return false;
    }
    
    // Add the referral
    graph[referrer].insert(candidate);
    referred_by[candidate] = referrer;
    
    return true;
}

std::unordered_set<std::string> ReferralNetwork::getDirectReferrals(const std::string& user) {
    if (graph.find(user) != graph.end()) {
        return graph[user];
    }
    return std::unordered_set<std::string>();
}

bool ReferralNetwork::hasUser(const std::string& user) {
    return graph.find(user) != graph.end();
}

void ReferralNetwork::printGraph() {
    std::cout << "Referral Network:" << std::endl;
    for (const auto& pair : graph) {
        std::cout << pair.first << " -> ";
        for (const auto& referral : pair.second) {
            std::cout << referral << " ";
        }
        std::cout << std::endl;
    }
}

// Helper method for cycle detection
bool ReferralNetwork::hasCycle(const std::string& from, const std::string& to) {
    // Check if adding edge from -> to would create a cycle
    // This happens if there's already a path from 'to' to 'from'
    std::unordered_set<std::string> visited;
    std::unordered_set<std::string> rec_stack;
    
    return dfsHasCycle(to, from, visited, rec_stack);
}

bool ReferralNetwork::dfsHasCycle(const std::string& current, const std::string& target,
                                  std::unordered_set<std::string>& visited,
                                  std::unordered_set<std::string>& rec_stack) {
    if (current == target) {
        return true; // Found a path back to target
    }
    
    if (visited.find(current) != visited.end()) {
        return false; // Already visited this node
    }
    
    visited.insert(current);
    rec_stack.insert(current);
    
    if (graph.find(current) != graph.end()) {
        for (const std::string& neighbor : graph[current]) {
            if (rec_stack.find(neighbor) != rec_stack.end() || 
                dfsHasCycle(neighbor, target, visited, rec_stack)) {
                return true;
            }
        }
    }
    
    rec_stack.erase(current);
    return false;
}

// Part 2: Full network reach

std::unordered_set<std::string> ReferralNetwork::getFullReach(const std::string& user) {
    std::unordered_set<std::string> reach;
    std::queue<std::string> queue;
    
    if (graph.find(user) == graph.end()) {
        return reach; // User doesn't exist
    }
    
    // BFS to find all reachable nodes
    queue.push(user);
    std::unordered_set<std::string> visited;
    visited.insert(user);
    
    while (!queue.empty()) {
        std::string current = queue.front();
        queue.pop();
        
        if (graph.find(current) != graph.end()) {
            for (const std::string& referral : graph[current]) {
                if (visited.find(referral) == visited.end()) {
                    visited.insert(referral);
                    reach.insert(referral);
                    queue.push(referral);
                }
            }
        }
    }
    
    return reach;
}

int ReferralNetwork::getTotalReferralCount(const std::string& user) {
    return getFullReach(user).size();
}

std::vector<std::pair<std::string, int>> ReferralNetwork::getTopReferrers(int k) {
    std::vector<std::pair<std::string, int>> referrers;
    
    // Calculate total referral count for each user
    for (const auto& pair : graph) {
        int count = getTotalReferralCount(pair.first);
        referrers.push_back({pair.first, count});
    }
    
    // Sort by referral count in descending order
    std::sort(referrers.begin(), referrers.end(), 
              [](const std::pair<std::string, int>& a, const std::pair<std::string, int>& b) {
                  return a.second > b.second;
              });
    
    // Return top k referrers
    if (k >= 0 && static_cast<size_t>(k) < referrers.size()) {
        referrers.resize(k);
    }
    
    return referrers;
}

// Part 3: Influencer identification

std::vector<std::pair<std::string, int>> ReferralNetwork::getUniqueReachExpansion(int k) {
    std::vector<std::pair<std::string, int>> result;
    std::unordered_set<std::string> global_covered;
    
    // Pre-compute reach for all users
    std::unordered_map<std::string, std::unordered_set<std::string>> user_reach;
    for (const auto& pair : graph) {
        user_reach[pair.first] = getFullReach(pair.first);
    }
    
    // Greedy algorithm: iteratively select user who adds most new candidates
    for (int i = 0; i < k && static_cast<size_t>(i) < graph.size(); i++) {
        std::string best_user;
        int max_new_coverage = 0;
        
        for (const auto& pair : graph) {
            const std::string& user = pair.first;
            
            // Skip if already selected
            bool already_selected = false;
            for (const auto& selected : result) {
                if (selected.first == user) {
                    already_selected = true;
                    break;
                }
            }
            if (already_selected) continue;
            
            // Count how many new candidates this user would add
            int new_coverage = 0;
            for (const std::string& candidate : user_reach[user]) {
                if (global_covered.find(candidate) == global_covered.end()) {
                    new_coverage++;
                }
            }
            
            if (new_coverage > max_new_coverage) {
                max_new_coverage = new_coverage;
                best_user = user;
            }
        }
        
        if (max_new_coverage > 0) {
            result.push_back({best_user, max_new_coverage});
            
            // Update global covered set
            for (const std::string& candidate : user_reach[best_user]) {
                global_covered.insert(candidate);
            }
        } else {
            break; // No more users can add new coverage
        }
    }
    
    return result;
}

std::vector<std::pair<std::string, double>> ReferralNetwork::getFlowCentrality() {
    std::vector<std::pair<std::string, double>> centrality;
    std::vector<std::string> all_users = getAllUsers();
    
    // Pre-compute shortest distances between all pairs
    std::unordered_map<std::string, std::unordered_map<std::string, int>> distances;
    for (const std::string& user : all_users) {
        distances[user] = getAllPairDistances(user);
    }
    
    // Calculate flow centrality for each user
    for (const std::string& v : all_users) {
        double centrality_score = 0.0;
        
        for (const std::string& s : all_users) {
            for (const std::string& t : all_users) {
                if (s != t && s != v && t != v) {
                    // Check if v lies on shortest path from s to t
                    int dist_s_v = distances[s][v];
                    int dist_v_t = distances[v][t];
                    int dist_s_t = distances[s][t];
                    
                    // If distances are valid and v is on shortest path
                    if (dist_s_v != -1 && dist_v_t != -1 && dist_s_t != -1 &&
                        dist_s_v + dist_v_t == dist_s_t) {
                        centrality_score += 1.0;
                    }
                }
            }
        }
        
        centrality.push_back({v, centrality_score});
    }
    
    // Sort by centrality score in descending order
    std::sort(centrality.begin(), centrality.end(),
              [](const std::pair<std::string, double>& a, const std::pair<std::string, double>& b) {
                  return a.second > b.second;
              });
    
    return centrality;
}

// Helper method to compute all-pair distances from a source using BFS
std::unordered_map<std::string, int> ReferralNetwork::getAllPairDistances(const std::string& source) {
    std::unordered_map<std::string, int> distances;
    std::queue<std::string> queue;
    
    queue.push(source);
    distances[source] = 0;
    
    while (!queue.empty()) {
        std::string current = queue.front();
        queue.pop();
        
        if (graph.find(current) != graph.end()) {
            for (const std::string& neighbor : graph[current]) {
                if (distances.find(neighbor) == distances.end()) {
                    distances[neighbor] = distances[current] + 1;
                    queue.push(neighbor);
                }
            }
        }
    }
    
    // Set unreachable nodes to -1
    for (const auto& pair : graph) {
        if (distances.find(pair.first) == distances.end()) {
            distances[pair.first] = -1;
        }
    }
    
    return distances;
}

// Utility methods

std::vector<std::string> ReferralNetwork::getAllUsers() {
    std::vector<std::string> users;
    for (const auto& pair : graph) {
        users.push_back(pair.first);
    }
    return users;
}

int ReferralNetwork::getUserCount() {
    return graph.size();
}

void ReferralNetwork::clear() {
    graph.clear();
    referred_by.clear();
}

// Part 4 & 5: Network Growth Simulation Implementation

NetworkSimulation::NetworkSimulation() {
    users.resize(INITIAL_USERS);
}

std::vector<double> NetworkSimulation::simulate(double p, int days) {
    std::vector<double> cumulative_referrals(days, 0.0);
    
    for (int day = 0; day < days; day++) {
        // Count active users with remaining capacity
        int active_count = 0;
        for (const auto& user : users) {
            if (user.is_active && user.capacity_left > 0) {
                active_count++;
            }
        }
        
        // Calculate expected referrals for this day
        double expected_today = active_count * p;
        
        // Update cumulative total
        cumulative_referrals[day] = (day == 0) ? expected_today : 
                                   cumulative_referrals[day-1] + expected_today;
        
        // Update user capacities based on expected referrals
        if (active_count > 0 && expected_today > 0) {
            // Simple approach: each active user has probability p of making a referral
            // So on average, p * active_count users make a referral
            // We randomly select which users based on the expected distribution
            
            int total_referrals_made = static_cast<int>(std::round(expected_today));
            
            // Distribute referrals among active users
            int users_processed = 0;
            for (auto& user : users) {
                if (user.is_active && user.capacity_left > 0 && users_processed < total_referrals_made) {
                    user.capacity_left--;
                    users_processed++;
                    
                    // User becomes inactive when capacity is exhausted
                    if (user.capacity_left <= 0) {
                        user.is_active = false;
                    }
                }
            }
        }
    }
    
    return cumulative_referrals;
}

int NetworkSimulation::days_to_target(double p, int target_total) {
    // Binary search for minimum days needed
    int left = 1, right = 10000; // reasonable upper bound
    int result = -1;
    
    while (left <= right) {
        int mid = (left + right) / 2;
        
        // Reset simulation state
        reset();
        
        // Run simulation for mid days
        auto cumulative = simulate(p, mid);
        
        if (cumulative.back() >= target_total) {
            result = mid;
            right = mid - 1; // Try fewer days
        } else {
            left = mid + 1;  // Need more days
        }
    }
    
    return result;
}

int NetworkSimulation::min_bonus_for_target(int days, int target_hires,
                                          std::function<double(int)> adoption_prob, 
                                          double eps) {
    // Binary search on bonus amount (in $10 increments)
    int left = 0, right = 100000; // $0 to $100,000
    int result = -1;
    
    while (left <= right) {
        int mid = (left + right) / 2;
        
        // Round to nearest $10 increment
        int bonus = ((mid + 5) / 10) * 10;
        
        // Get probability for this bonus
        double prob = adoption_prob(bonus);
        
        // Reset and run simulation
        reset();
        auto sim_result = simulate(prob, days);
        
        // Check if target is achieved
        if (sim_result.back() >= target_hires - eps) {
            result = bonus;
            right = mid - 1; // Try smaller bonus
        } else {
            left = mid + 1;  // Need bigger bonus
        }
    }
    
    return result;
}

void NetworkSimulation::reset() {
    users.clear();
    users.resize(INITIAL_USERS);
    // Users are automatically initialized with capacity=10, active=true
}

int NetworkSimulation::getActiveUserCount() const {
    int count = 0;
    for (const auto& user : users) {
        if (user.is_active && user.capacity_left > 0) {
            count++;
        }
    }
    return count;
} 