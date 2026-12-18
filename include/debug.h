#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include <tuple>
#include <utility>
#include <ranges>
#include <queue>
#include <stack>

namespace _debug {
    // Primitives & Strings
    void _print(int x) { std::cerr << x; }
    void _print(long long x) { std::cerr << x; }
    void _print(unsigned long long x) { std::cerr << x; }
    void _print(double x) { std::cerr << std::fixed << std::setprecision(6) << x; }
    void _print(long double x) { std::cerr << std::fixed << std::setprecision(6) << x; }
    void _print(char x) { std::cerr << '\'' << x << '\''; }
    void _print(const std::string& x) { std::cerr << '"' << x << '"'; }
    void _print(const char* x) { std::cerr << '"' << x << '"'; }
    void _print(bool x) { std::cerr << (x ? "true" : "false"); }

    // Forward declarations for nested containers
    template <typename T, typename V> void _print(const std::pair<T, V>& p);
    template <typename... Args> void _print(const std::tuple<Args...>& t);
    template <typename T> void _print(std::queue<T> q);
    template <typename T> void _print(std::stack<T> s);
    template <typename T, typename C, typename Comp> void _print(std::priority_queue<T, C, Comp> pq);
    template <typename T> requires std::ranges::range<T> && (!std::same_as<T, std::string>)
    void _print(const T& v);

    // Pairs & Tuples
    template <typename T, typename V>
    void _print(const std::pair<T, V>& p) {
        std::cerr << '{'; _print(p.first); std::cerr << ", "; _print(p.second); std::cerr << '}';
    }

    template <typename... Args>
    void _print(const std::tuple<Args...>& t) {
        std::cerr << '(';
        std::apply([](const auto&... args) {
            size_t i = 0;
            ((std::cerr << (i++ ? ", " : ""), _print(args)), ...);
        }, t);
        std::cerr << ')';
    }

    // Container Adapters (passed by value to preserve original)
    template <typename T>
    void _print(std::queue<T> q) {
        std::cerr << "queue[";
        bool first = true;
        while (!q.empty()) {
            if (!first) std::cerr << ", ";
            _print(q.front());
            q.pop();
            first = false;
        }
        std::cerr << ']';
    }

    template <typename T>
    void _print(std::stack<T> s) {
        std::cerr << "stack(top->)[";
        bool first = true;
        while (!s.empty()) {
            if (!first) std::cerr << ", ";
            _print(s.top());
            s.pop();
            first = false;
        }
        std::cerr << ']';
    }

    template <typename T, typename C, typename Comp>
    void _print(std::priority_queue<T, C, Comp> pq) {
        std::cerr << "pq[";
        bool first = true;
        while (!pq.empty()) {
            if (!first) std::cerr << ", ";
            _print(pq.top());
            pq.pop();
            first = false;
        }
        std::cerr << ']';
    }

    // Any STL Range (vector, set, map, deque, array, etc.)
    template <typename T> requires std::ranges::range<T> && (!std::same_as<T, std::string>)
    void _print(const T& v) {
        std::cerr << '[';
        bool first = true;
        for (const auto& i : v) {
            if (!first) std::cerr << ", ";
            _print(i);
            first = false;
        }
        std::cerr << ']';
    }

    // Variadic unpacker
    void _dbg_out() { std::cerr << "]\n"; }
    template <typename Head, typename... Tail>
    void _dbg_out(Head H, Tail... T) {
        _print(H);
        if (sizeof...(T)) std::cerr << ", ";
        _dbg_out(T...);
    }
    template <typename T> requires std::ranges::range<T>
    void _dbg_2d(const char* name, int line, const T& mat) {
    std::cerr << "[Line " << line << "] (" << name << "):\n";
    int r = 0;
    for (const auto& row : mat) {
        std::cerr << "  [" << r++ << "]: ";
        _print(row);
        std::cerr << '\n';
    }
}
}




// Add at the bottom of include/debug.h:
#define dbg2d(mat) _debug::_dbg_2d(#mat, __LINE__, mat)


#define dbg(...) std::cerr << "[Line " << __LINE__ << "] (" << #__VA_ARGS__ << ") = [", _debug::_dbg_out(__VA_ARGS__)
