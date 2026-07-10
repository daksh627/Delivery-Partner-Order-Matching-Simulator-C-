# Delivery Partner-Order Matching: Greedy vs. Optimal Bipartite Matching

A C++ simulation that models the core assignment problem behind food-delivery
logistics — matching delivery partners to orders — and compares a naive
greedy strategy against an exact optimal solution using Kuhn's algorithm for
maximum bipartite matching.

## Problem

Given:
- A set of **restaurants**, each with a pickup radius (partners within that
  radius are eligible to pick up from it)
- A set of **delivery partners**, each with a location
- A set of **orders**, each tied to a restaurant

Each partner can deliver at most one order at a time, and each order needs
exactly one partner. The goal is to **maximize the number of orders
delivered**, given that a partner is only eligible for an order if they're
within that restaurant's pickup radius.

This is a classic **maximum bipartite matching** problem:
- **Left set**: delivery partners
- **Right set**: orders
- **Edge**: partner is eligible for that order's restaurant
- **Objective**: maximize the number of matched (partner, order) pairs

## Two strategies compared

| Strategy | Approach | Guarantee |
|---|---|---|
| **Greedy nearest-first** | For each order, assign the nearest free eligible partner | Fast, but can lock in suboptimal choices early and strand later orders |
| **Kuhn's algorithm** | Exact maximum bipartite matching using augmenting paths | Provably optimal — always matches the maximum possible number of orders |

Greedy is what a naive real-time dispatch system might do: assign the
closest available partner as each order comes in. It's fast and simple, but
because it commits partners immediately without looking ahead, it can burn a
partner on an order that had other eligible partners available — leaving a
*different* order with no eligible partner left at all. Kuhn's algorithm
avoids this by finding augmenting paths that can re-route earlier
assignments to free up a better overall matching.

## Example result

```
Restaurants: 8  Partners: 20  Orders: 30  Seed: 22

Greedy nearest-first: orders delivered = 8 / 30
Kuhn's max matching:  orders delivered = 10 / 30

Kuhn's delivered 2 more order(s) than greedy.
```

In this run, Kuhn's algorithm delivers **25% more orders** than greedy with
the exact same partners, restaurants, and orders — purely from making
globally optimal instead of locally optimal assignment decisions.

## Build & run

```bash
g++ -std=c++17 -O2 -o app main.cpp
./app [numRestaurants] [numPartners] [numOrders] [seed]
```

All arguments are optional (defaults: `4 15 20 42`). Example:

```bash
./app 8 20 30 22
```

## Project structure

| File | Purpose |
|---|---|
| `main.cpp` | Random instance generation, greedy baseline, Kuhn's runner, CLI |
| `entities.hpp` | Core data types: `Point`, `Restaurant`, `Partner`, `Order` |
| `matching.hpp` | Generic reusable `BipartiteMatcher` implementing Kuhn's algorithm |

## Complexity

Kuhn's algorithm runs in **O(V · E)** — for each of the V partners, it does
a DFS over the eligibility graph looking for an augmenting path, which
costs O(E) in the worst case. For the problem sizes here (hundreds of
partners/orders) this is fast in practice (single-digit milliseconds); for
much larger instances, **Hopcroft-Karp** (O(E√V)) would be the next
optimization.

## Design note: why not extend this to order bundling?

An earlier version of this project explored **bundling** — letting a
partner deliver two orders from the same restaurant in one trip if the
drop-off locations were close enough. That turns out to break the clean
bipartite structure: whether two *orders* can be bundled together depends
on the orders themselves, not just on partner-order eligibility, which
pushes the problem toward 3-dimensional / general-graph matching (needing
something like the Blossom algorithm) rather than a straightforward
bipartite one. The version here deliberately keeps to the pure
partner-order matching case, where Kuhn's algorithm is exact and optimal.

## Possible extensions

- Weighted matching (e.g. prioritize by order value or delivery SLA)
- Hopcroft-Karp for larger-scale performance
- Re-introduce bundling as a general (non-bipartite) matching problem
- Online/streaming variant, since real dispatch doesn't know all future
  orders in advance
