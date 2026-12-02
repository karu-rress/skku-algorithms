/**
 *
 * water.cpp
 *
 * SWE2016 Algorithms
 * Homework 1 - Problem 1
 *
 * Garden Water Supply
 * - input: input.txt
 * - output: output.txt
 *
 * ------------------------------
 * NOTE: (ENVIRONMENT)
 * ------------------------------
 * THIS CODE SHOULD BE COMPILED IN C++17 ENVIRONMENT
 * (-std=c++17)
 * ------------------------------
 *
 */

#include <algorithm>
#include <deque>
#include <fstream>
#include <iostream>
#include <tuple>
#include <vector>

using namespace std;

// Friend structure
struct Friend {
    long long t; // arrival time
    long long a; // maximum amount of water
    long long b; // cost per liter
};

// Water information
struct WaterInfo {
    long long cost;
    long long amount;
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n; // number of friends
    int m; // minutes the system must operate
    int c; // maximum capacity of the system
    int c0; // initial amount of water in the system

    // Step 1. Read input from input.txt
    ifstream fin("input.txt");
    fin >> n >> m >> c >> c0;

    vector<Friend> friends(n); // vector storing friends' information
    for (Friend &frd : friends) {
        fin >> frd.t >> frd.a >> frd.b;
    }
    fin.close();

    // Step 2. Sort friends by arrival time (and cost)
    sort(begin(friends), end(friends), [](const Friend &f1, const Friend &f2) {
        return tie(f1.t, f1.b) < tie(f2.t, f2.b);
    });

    long long total_cost = 0LL; // total cost in dollars
    long long current_water = c0; // current water level in the system
    long long current_time = 0LL; // current time in minutes

    // instead of pouring water in one place,
    // tag each water information to manage it.
    deque<WaterInfo> water; // dequeue storing water data
    water.push_back({ 0LL, c0 }); // already contains c0 liters of water

    // Step 3. Simulate the watering process
    // looping with not m but n, as n < m
    for (int i = 0; i <= n; i++) {
        long long next_time = (i < n) ? friends[i].t : m; // next friend arrival
        long long delta_t = next_time - current_time; // time difference

        // Consumes water until friend arrives, or water run out
        while (delta_t > 0LL && !water.empty()) {
            // Simulates time flows
            long long use = min(delta_t, water.front().amount);
            total_cost += use * water.front().cost;
            water.front().amount -= use;
            current_water -= use;
            delta_t -= use;

            // if consumed all water, use next water
            if (water.front().amount == 0LL) {
                water.pop_front();
            }
        }
        // delta_t > 0: time remains but water ran out (FAIL)
        if (delta_t > 0LL) {
            total_cost = -1LL; // mark as fail
            break;
        }

        current_time = next_time; // time flows
        if (i == n)
            break; // reaching the end time

        // New friend arrives
        // variable '_' should be discarded (maybe_unused)
        [[maybe_unused]] auto [_, new_a, new_b] = friends[i];
        long long push_amount = 0LL;

        // if the price of new water is cheaper than we already have,
        // then we can reduce total cost by replacing it.
        while (new_a > 0LL && !water.empty() && water.back().cost > new_b) {
            long long replace_amount = min(new_a, water.back().amount);
            water.back().amount -= replace_amount;
            new_a -= replace_amount;
            push_amount += replace_amount;

            if (water.back().amount == 0LL) {
                water.pop_back();
            }
        }

        // get water until the system is full
        if (long long free_space = c - current_water; new_a > 0LL && free_space > 0LL) {
            long long add_amount = min(new_a, free_space);
            new_a -= add_amount;
            current_water += add_amount;
            push_amount += add_amount;
        }

        // the amount to purchase is now determined
        if (push_amount > 0LL) {
            water.push_back({ new_b, push_amount });
        }
    }

    // Step 4. Save the output
    ofstream fout("output.txt");
    fout << total_cost << endl;
    fout.close();

    return 0;
}