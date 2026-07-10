#pragma once
#include <vector>

// Maximum bipartite matching, left set size n, right set size m.
// addEdge(l, r) means left node l is compatible with right node r.
// maxMatching() returns match count; getMatchRight()[r] = matched left node or -1.
class BipartiteMatcher {
public:
    BipartiteMatcher(int leftSize, int rightSize)
        : adj_(leftSize), matchRight_(rightSize, -1), n_(leftSize) {}

    void addEdge(int left, int right) { adj_[left].push_back(right); }

    int maxMatching() {
        int result = 0;
        for (int l = 0; l < n_; ++l) {
            std::vector<bool> visited(matchRight_.size(), false);
            if (tryKuhn(l, visited)) ++result;
        }
        return result;
    }

    const std::vector<int>& getMatchRight() const { return matchRight_; }

private:
    std::vector<std::vector<int>> adj_;
    std::vector<int> matchRight_;
    int n_;

    // Try to find an augmenting path starting from left node l.
    bool tryKuhn(int l, std::vector<bool>& visited) {
        for (int r : adj_[l]) {
            if (visited[r]) continue;
            visited[r] = true;
            // r is free, or the left node currently matched to r can be
            // re-routed to a different right node (the augmenting step).
            if (matchRight_[r] == -1 || tryKuhn(matchRight_[r], visited)) {
                matchRight_[r] = l;
                return true;
            }
        }
        return false;
    }
};
