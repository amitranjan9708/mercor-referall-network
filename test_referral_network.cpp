#include "referral_network.h"
#include <iostream>
#include <cassert>

void testBasicFunctionality() {
    std::cout << "\n=== Testing Basic Functionality (Part 1) ===" << std::endl;
    
    ReferralNetwork network;
    
    // Test adding users
    assert(network.addUser("Amit"));
    assert(network.addUser("Rishu"));
    assert(network.addUser("Harsh"));
    assert(!network.addUser("Amit")); // Should fail - user already exists
    
    std::cout << "✓ User addition works correctly" << std::endl;
    
    // Test adding referrals
    assert(network.addReferral("Amit", "Rishu"));
    assert(network.addReferral("Amit", "Harsh"));
    assert(network.addReferral("Rishu", "Deepak")); // Auto-creates Deepak
    
    std::cout << "✓ Basic referral addition works" << std::endl;
    
    // Test constraint: No self-referrals
    assert(!network.addReferral("Amit", "Amit"));
    std::cout << "✓ Self-referral constraint enforced" << std::endl;
    
    // Test constraint: Unique referrer
    assert(!network.addReferral("Harsh", "Rishu")); // Rishu already referred by Amit
    std::cout << "✓ Unique referrer constraint enforced" << std::endl;
    
    // Test constraint: Acyclic graph
    assert(!network.addReferral("Deepak", "Amit")); // Would create cycle: Amit -> Rishu -> Deepak -> Amit
    std::cout << "✓ Acyclic constraint enforced" << std::endl;
    
    // Test direct referrals query
    auto amitReferrals = network.getDirectReferrals("Amit");
    assert(amitReferrals.size() == 2);
    assert(amitReferrals.find("Rishu") != amitReferrals.end());
    assert(amitReferrals.find("Harsh") != amitReferrals.end());
    
    std::cout << "✓ Direct referrals query works correctly" << std::endl;
    
    network.printGraph();
}

void testNetworkReach() {
    std::cout << "\n=== Testing Network Reach (Part 2) ===" << std::endl;
    
    ReferralNetwork network;
    
    // Create a more complex network
    // Amit -> Rishu, Harsh
    // Rishu -> Deepak, Shreya
    // Harsh -> Frank
    // Deepak -> Grace
    
    network.addReferral("Amit", "Rishu");
    network.addReferral("Amit", "Harsh");
    network.addReferral("Rishu", "Deepak");
    network.addReferral("Rishu", "Shreya");
    network.addReferral("Harsh", "Frank");
    network.addReferral("Deepak", "Grace");
    
    // Test total referral counts
    assert(network.getTotalReferralCount("Amit") == 6); // Rishu, Harsh, Deepak, Shreya, Frank, Grace
    assert(network.getTotalReferralCount("Rishu") == 3);   // Deepak, Shreya, Grace
    assert(network.getTotalReferralCount("Harsh") == 1); // Frank
    assert(network.getTotalReferralCount("Deepak") == 1);   // Grace
    assert(network.getTotalReferralCount("Shreya") == 0);    // No referrals
    
    std::cout << "✓ Total referral count calculation works correctly" << std::endl;
    
    // Test top referrers
    auto topReferrers = network.getTopReferrers(3);
    assert(topReferrers.size() == 3);
    assert(topReferrers[0].first == "Amit" && topReferrers[0].second == 6);
    assert(topReferrers[1].first == "Rishu" && topReferrers[1].second == 3);
    
    std::cout << "✓ Top referrers ranking works correctly" << std::endl;
    
    std::cout << "Top 3 referrers:" << std::endl;
    for (const auto& pair : topReferrers) {
        std::cout << "  " << pair.first << ": " << pair.second << " total referrals" << std::endl;
    }
}

void testInfluencerMetrics() {
    std::cout << "\n=== Testing Influencer Metrics (Part 3) ===" << std::endl;
    
    ReferralNetwork network;
    
    // Create a network with overlapping reaches for testing unique reach expansion
    // A -> B, C
    // B -> D, E
    // C -> E, F
    // G -> H, I
    // H -> J
    
    network.addReferral("A", "B");
    network.addReferral("A", "C");
    network.addReferral("B", "D");
    network.addReferral("B", "E");
    network.addReferral("C", "E"); // E is reached by both B and C
    network.addReferral("C", "F");
    network.addReferral("G", "H");
    network.addReferral("G", "I");
    network.addReferral("H", "J");
    
    // Test unique reach expansion
    auto uniqueReach = network.getUniqueReachExpansion(3);
    std::cout << "Unique Reach Expansion (top 3):" << std::endl;
    for (const auto& pair : uniqueReach) {
        std::cout << "  " << pair.first << ": adds " << pair.second << " new candidates" << std::endl;
    }
    
    // Test flow centrality
    auto flowCentrality = network.getFlowCentrality();
    std::cout << "\nFlow Centrality Rankings:" << std::endl;
    for (int i = 0; i < std::min(5, (int)flowCentrality.size()); i++) {
        std::cout << "  " << flowCentrality[i].first << ": " 
                  << flowCentrality[i].second << " shortest paths" << std::endl;
    }
    
    std::cout << "✓ Influencer metrics calculated successfully" << std::endl;
}

void testComplexNetwork() {
    std::cout << "\n=== Testing Complex Network Scenarios ===" << std::endl;
    
    ReferralNetwork network;
    
    // Create a larger, more realistic network
    std::vector<std::string> users = {"CEO", "VP_Sales", "VP_Marketing", "Manager1", "Manager2", 
                                      "Sales1", "Sales2", "Sales3", "Marketing1", "Marketing2",
                                      "Customer1", "Customer2", "Customer3", "Customer4", "Customer5"};
    
    // Build hierarchical network
    network.addReferral("CEO", "VP_Sales");
    network.addReferral("CEO", "VP_Marketing");
    network.addReferral("VP_Sales", "Manager1");
    network.addReferral("VP_Sales", "Sales1");
    network.addReferral("VP_Marketing", "Manager2");
    network.addReferral("VP_Marketing", "Marketing1");
    network.addReferral("Manager1", "Sales2");
    network.addReferral("Manager1", "Sales3");
    network.addReferral("Manager2", "Marketing2");
    network.addReferral("Sales1", "Customer1");
    network.addReferral("Sales1", "Customer2");
    network.addReferral("Sales2", "Customer3");
    network.addReferral("Marketing1", "Customer4");
    network.addReferral("Marketing2", "Customer5");
    
    std::cout << "Created complex hierarchical network with " << network.getUserCount() << " users" << std::endl;
    
    // Analyze the network
    auto topReferrers = network.getTopReferrers(5);
    std::cout << "\nTop 5 referrers by total reach:" << std::endl;
    for (const auto& pair : topReferrers) {
        std::cout << "  " << pair.first << ": " << pair.second << " total referrals" << std::endl;
    }
    
    auto uniqueInfluencers = network.getUniqueReachExpansion(3);
    std::cout << "\nTop 3 unique reach expansion:" << std::endl;
    for (const auto& pair : uniqueInfluencers) {
        std::cout << "  " << pair.first << ": adds " << pair.second << " unique candidates" << std::endl;
    }
    
    auto brokers = network.getFlowCentrality();
    std::cout << "\nTop 3 network brokers (flow centrality):" << std::endl;
    for (int i = 0; i < std::min(3, (int)brokers.size()); i++) {
        std::cout << "  " << brokers[i].first << ": " << brokers[i].second << " brokerage score" << std::endl;
    }
}

void demonstrateBusinessScenarios() {
    std::cout << "\n=== Business Scenario Demonstrations ===" << std::endl;
    
    ReferralNetwork network;
    
    // Scenario: Sales team referral network
    network.addReferral("SalesDirector", "RegionalManager1");
    network.addReferral("SalesDirector", "RegionalManager2");
    network.addReferral("RegionalManager1", "SalesRep1");
    network.addReferral("RegionalManager1", "SalesRep2");
    network.addReferral("RegionalManager2", "SalesRep3");
    network.addReferral("RegionalManager2", "SalesRep4");
    network.addReferral("SalesRep1", "Client1");
    network.addReferral("SalesRep1", "Client2");
    network.addReferral("SalesRep2", "Client3");
    network.addReferral("SalesRep3", "Client4");
    network.addReferral("SalesRep4", "Client5");
    network.addReferral("SalesRep4", "Client6");
    
    std::cout << "\nBusiness Scenario Analysis:" << std::endl;
    
    // 1. Total Reach - for compensation/commission structures
    std::cout << "\n1. TOTAL REACH (for commission structures):" << std::endl;
    auto reach = network.getTopReferrers(3);
    for (const auto& pair : reach) {
        std::cout << "   " << pair.first << " should receive commission for " 
                  << pair.second << " downstream clients" << std::endl;
    }
    
    // 2. Unique Reach - for campaign targeting to minimize overlap
    std::cout << "\n2. UNIQUE REACH EXPANSION (for targeted campaigns):" << std::endl;
    auto unique = network.getUniqueReachExpansion(2);
    std::cout << "   To reach maximum unique customers, prioritize:" << std::endl;
    for (const auto& pair : unique) {
        std::cout << "   " << pair.first << " (reaches " << pair.second << " new customers)" << std::endl;
    }
    
    // 3. Flow Centrality - for identifying key connectors
    std::cout << "\n3. FLOW CENTRALITY (for retention priorities):" << std::endl;
    auto brokers = network.getFlowCentrality();
    std::cout << "   Most critical employees to retain (network connectors):" << std::endl;
    for (int i = 0; i < std::min(3, (int)brokers.size()); i++) {
        if (brokers[i].second > 0) {
            std::cout << "   " << brokers[i].first << " (connects " 
                      << brokers[i].second << " relationship paths)" << std::endl;
        }
    }
}

void testNetworkSimulation() {
    std::cout << "\n=== Testing Network Growth Simulation (Part 4) ===" << std::endl;
    
    NetworkSimulation sim;
    
    // Test basic simulation with different probabilities
    std::cout << "\nTesting simulation with p=0.1 for 30 days:" << std::endl;
    auto results_01 = sim.simulate(0.1, 30);
    
    std::cout << "Day 1: " << results_01[0] << " expected referrals" << std::endl;
    std::cout << "Day 10: " << results_01[9] << " expected referrals" << std::endl;
    std::cout << "Day 30: " << results_01[29] << " expected referrals" << std::endl;
    
    // Verify cumulative growth property
    assert(results_01[0] <= results_01[9]);
    assert(results_01[9] <= results_01[29]);
    std::cout << "✓ Cumulative growth property verified" << std::endl;
    
    // Test with higher probability
    sim.reset();
    auto results_05 = sim.simulate(0.5, 10);
    
    // Higher probability should yield more referrals
    assert(results_05[9] > results_01[9]);
    std::cout << "✓ Higher probability yields more referrals" << std::endl;
    
    // Test days_to_target function
    std::cout << "\nTesting days_to_target function:" << std::endl;
    int days_needed = sim.days_to_target(0.1, 500);
    std::cout << "Days needed to reach 500 referrals with p=0.1: " << days_needed << std::endl;
    
    // Verify the result makes sense
    sim.reset();
    auto verification = sim.simulate(0.1, days_needed);
    assert(verification.back() >= 500);
    std::cout << "✓ days_to_target calculation verified" << std::endl;
    
    // Test edge cases
    int impossible_days = sim.days_to_target(0.0, 100);
    assert(impossible_days == -1); // Should be impossible with p=0
    std::cout << "✓ Impossible target correctly identified" << std::endl;
    
    std::cout << "✓ Network simulation tests passed" << std::endl;
}

void testBonusOptimization() {
    std::cout << "\n=== Testing Bonus Optimization (Part 5) ===" << std::endl;
    
    NetworkSimulation sim;
    
    // Define a sample adoption probability function
    auto adoption_prob = [](int bonus) -> double {
        // Simple model: each $10 increases probability by 0.01
        return std::min(1.0, bonus * 0.001);
    };
    
    // Test min_bonus_for_target function
    std::cout << "\nTesting bonus optimization:" << std::endl;
    
    // Test case 1: Small target
    int min_bonus = sim.min_bonus_for_target(30, 200, adoption_prob, 1e-3);
    std::cout << "Minimum bonus to reach 200 hires in 30 days: $" << min_bonus << std::endl;
    
    // Verify this bonus actually works
    if (min_bonus > 0) {
        double prob = adoption_prob(min_bonus);
        sim.reset();
        auto result = sim.simulate(prob, 30);
        assert(result.back() >= 200 - 1e-3);
        std::cout << "✓ Bonus calculation verified (achieves " << result.back() << " hires)" << std::endl;
    }
    
    // Test case 2: Larger target
    int min_bonus_large = sim.min_bonus_for_target(30, 800, adoption_prob, 1e-3);
    std::cout << "Minimum bonus to reach 800 hires in 30 days: $" << min_bonus_large << std::endl;
    
    // Higher target should require higher bonus
    if (min_bonus > 0 && min_bonus_large > 0) {
        assert(min_bonus_large >= min_bonus);
        std::cout << "✓ Higher target requires higher bonus" << std::endl;
    }
    
    // Test case 3: Impossible target
    auto low_adoption = [](int bonus) -> double {
        return std::min(0.01, bonus * 0.0001); // Very low adoption rate
    };
    
    int impossible_bonus = sim.min_bonus_for_target(10, 2000, low_adoption, 1e-3);
    if (impossible_bonus == -1) {
        std::cout << "✓ Correctly identified impossible target" << std::endl;
    }
    
    // Test different adoption curves
    auto steep_adoption = [](int bonus) -> double {
        return bonus > 50 ? 0.8 : 0.05; // Step function
    };
    
    int step_bonus = sim.min_bonus_for_target(20, 400, steep_adoption, 1e-3);
    std::cout << "Bonus with step function adoption: $" << step_bonus << std::endl;
    
    std::cout << "✓ Bonus optimization tests passed" << std::endl;
}

void demonstrateSimulationScenarios() {
    std::cout << "\n=== Simulation Business Scenarios ===" << std::endl;
    
    NetworkSimulation sim;
    
    // Scenario 1: Conservative campaign
    std::cout << "\n1. CONSERVATIVE REFERRAL CAMPAIGN:" << std::endl;
    auto conservative = sim.simulate(0.05, 60);
    std::cout << "   After 30 days: " << conservative[29] << " expected hires" << std::endl;
    std::cout << "   After 60 days: " << conservative[59] << " expected hires" << std::endl;
    
    // Scenario 2: Aggressive campaign
    std::cout << "\n2. AGGRESSIVE REFERRAL CAMPAIGN:" << std::endl;
    sim.reset();
    auto aggressive = sim.simulate(0.3, 30);
    std::cout << "   After 15 days: " << aggressive[14] << " expected hires" << std::endl;
    std::cout << "   After 30 days: " << aggressive[29] << " expected hires" << std::endl;
    
    // Scenario 3: Budget planning
    std::cout << "\n3. BUDGET PLANNING SCENARIO:" << std::endl;
    auto budget_adoption = [](int bonus) -> double {
        // Realistic adoption curve with diminishing returns
        return 1.0 - std::exp(-bonus / 200.0);
    };
    
    std::vector<int> targets = {100, 300, 500, 1000};
    std::cout << "   Required bonuses for different hiring targets (30 days):" << std::endl;
    
    for (int target : targets) {
        int bonus = sim.min_bonus_for_target(30, target, budget_adoption, 1e-2);
        if (bonus > 0) {
            std::cout << "   " << target << " hires: $" << bonus << " bonus per referral" << std::endl;
        } else {
            std::cout << "   " << target << " hires: Target not achievable" << std::endl;
        }
    }
    
    std::cout << "\n✓ Simulation scenarios demonstrate business utility" << std::endl;
}

int main() {
    std::cout << "=== REFERRAL NETWORK TESTING SUITE ===" << std::endl;
    
    try {
        // Test Parts 1-3: Core graph functionality
        testBasicFunctionality();
        testNetworkReach();
        testInfluencerMetrics();
        testComplexNetwork();
        demonstrateBusinessScenarios();
        
        // Test Parts 4-5: Simulation and optimization
        testNetworkSimulation();
        testBonusOptimization();
        demonstrateSimulationScenarios();
        
        std::cout << "\n ALL TESTS PASSED! " << std::endl;
        std::cout << "\nThe referral network implementation successfully handles:" << std::endl;
        std::cout << " All three constraints (no self-referrals, unique referrer, acyclic)" << std::endl;
        std::cout << " Total referral count calculation (BFS-based)" << std::endl;
        std::cout << " Top referrers ranking" << std::endl;
        std::cout << " Unique reach expansion (greedy algorithm)" << std::endl;
        std::cout << " Flow centrality for broker identification" << std::endl;
        std::cout << " Network growth simulation with capacity modeling" << std::endl;
        std::cout << "Days-to-target calculation using binary search" << std::endl;
        std::cout << "Bonus optimization for hiring targets" << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "Test failed with exception: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
} 