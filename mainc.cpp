#include <iostream>
#include <vector>
#include <random>
#include <iomanip>
#include "entities.hpp"
#include "matching.hpp"

bool eligible(const Partner& p, const Restaurant& r) {
    return dist(p.loc, r.loc) <= r.radius;
}

// ---------- Greedy baseline: assign nearest free eligible partner to each order ----------
int runGreedy(const std::vector<Partner>& partners,
              const std::vector<Restaurant>& restaurants,
              const std::vector<Order>& orders) {
    std::vector<bool> used(partners.size(), false);
    int delivered = 0;

    for (const auto& o : orders) {
        const Restaurant& r = restaurants[o.restaurantId];
        int best = -1;
        double bestD = 1e18;
        for (size_t p = 0; p < partners.size(); ++p) {
            if (used[p] || !eligible(partners[p], r)) continue;
            double d = dist(partners[p].loc, r.loc);
            if (d < bestD) { bestD = d; best = (int)p; }
        }
        if (best != -1) {
            used[best] = true;
            ++delivered;
        }
    }
    return delivered;
}

// ---------- Kuhn's: exact maximum bipartite matching between partners and orders ----------
int runKuhn(const std::vector<Partner>& partners,
            const std::vector<Restaurant>& restaurants,
            const std::vector<Order>& orders) {
    int numPartners = (int)partners.size();
    int numOrders    = (int)orders.size();

    BipartiteMatcher matcher(numPartners, numOrders);
    for (int p = 0; p < numPartners; ++p)
        for (int o = 0; o < numOrders; ++o)
            if (eligible(partners[p], restaurants[orders[o].restaurantId]))
                matcher.addEdge(p, o);

    return matcher.maxMatching();
}

int main(int argc, char** argv) {
    int numRestaurants = argc > 1 ? std::stoi(argv[1]) : 4;
    int numPartners     = argc > 2 ? std::stoi(argv[2]) : 15;
    int numOrders        = argc > 3 ? std::stoi(argv[3]) : 20;
    unsigned seed         = argc > 4 ? (unsigned)std::stoul(argv[4]) : 42;

    if (numRestaurants < 1) {
        std::cerr << "Error: numRestaurants must be >= 1 (got " << numRestaurants << ")\n";
        return 1;
    }
    if (numPartners < 0 || numOrders < 0) {
        std::cerr << "Error: numPartners and numOrders must be >= 0\n";
        return 1;
    }

    std::mt19937 rng(seed);
    std::uniform_real_distribution<double> coord(0.0, 20.0);
    std::uniform_real_distribution<double> restRadius(2.0, 6.0);
    std::uniform_int_distribution<int> restPick(0, numRestaurants - 1);

    std::vector<Restaurant> restaurants;
    for (int i = 0; i < numRestaurants; ++i)
        restaurants.push_back({i, {coord(rng), coord(rng)}, restRadius(rng)});

    std::vector<Partner> partners;
    for (int i = 0; i < numPartners; ++i)
        partners.push_back({i, {coord(rng), coord(rng)}});

    std::vector<Order> orders;
    for (int i = 0; i < numOrders; ++i)
        orders.push_back({i, restPick(rng), {coord(rng), coord(rng)}});

    std::cout << "Restaurants: " << numRestaurants << "  Partners: " << numPartners
              << "  Orders: " << numOrders << "  Seed: " << seed << "\n\n";

    int greedyOrders = runGreedy(partners, restaurants, orders);
    int kuhnOrders     = runKuhn(partners, restaurants, orders);

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Greedy nearest-first: orders delivered = " << greedyOrders << " / " << numOrders << "\n";
    std::cout << "Kuhn's max matching:  orders delivered = " << kuhnOrders    << " / " << numOrders << "\n\n";

    if (kuhnOrders > greedyOrders)
        std::cout << "Kuhn's delivered " << (kuhnOrders - greedyOrders) << " more order(s) than greedy.\n";
    else
        std::cout << "Greedy matched the same count here (try fewer partners or a smaller restaurant radius to see the gap).\n";

    return 0;
}
