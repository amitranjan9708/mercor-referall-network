#ifndef REFERRAL_NETWORK_H
#define REFERRAL_NETWORK_H

#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <string>
#include <queue>
#include <algorithm>
#include <iostream>
#include <functional>
#include <cmath>

class ReferralNetwork {
private:
    // Adjacency list: referrer -> set of direct referrals
    std::unordered_map<std::string, std::unordered_set<std::string>> graph;
    
    // Reverse mapping: candidate -> referrer (for unique referrer constraint)
    std::unordered_map<std::string, std::string> referred_by;
    
    // Helper methods
    bool hasCycle(const std::string& from, const std::string& to);
    bool dfsHasCycle(const std::string& current, const std::string& target, 
                     std::unordered_set<std::string>& visited, 
                     std::unordered_set<std::string>& rec_stack);
    std::unordered_set<std::string> getFullReach(const std::string& user);
    std::unordered_map<std::string, int> getAllPairDistances(const std::string& source);

public:
    // Part 1: Core functionality
    bool addUser(const std::string& user);
    bool addReferral(const std::string& referrer, const std::string& candidate);
    std::unordered_set<std::string> getDirectReferrals(const std::string& user);
    bool hasUser(const std::string& user);
    void printGraph();
    
    // Part 2: Full network reach
    int getTotalReferralCount(const std::string& user);
    std::vector<std::pair<std::string, int>> getTopReferrers(int k);
    
    // Part 3: Influencer identification
    std::vector<std::pair<std::string, int>> getUniqueReachExpansion(int k);
    std::vector<std::pair<std::string, double>> getFlowCentrality();
    
    // Utility methods
    std::vector<std::string> getAllUsers();
    int getUserCount();
    void clear();
};

// Part 4 & 5: Network Growth Simulation and Bonus Optimization
class NetworkSimulation {
private:
    struct User {
        int capacity_left;
        bool is_active;
        
        User() : capacity_left(10), is_active(true) {}
    };
    
    std::vector<User> users;
    static const int INITIAL_USERS = 100;
    static const int MAX_CAPACITY = 10;
    
public:
    NetworkSimulation();
    
    // Part 4: Growth simulation
    std::vector<double> simulate(double p, int days);
    int days_to_target(double p, int target_total);
    
    // Part 5: Bonus optimization
    int min_bonus_for_target(int days, int target_hires, 
                           std::function<double(int)> adoption_prob, double eps);
    
    // Utility methods
    void reset();
    int getActiveUserCount() const;
};

#endif // REFERRAL_NETWORK_H 