#pragma once
#include <iostream>
#include <string>

static int testsPassed = 0;
static int testsFailed = 0;

inline void check(bool condition, const char* text, const char* file, int line) {
    if (condition) {
        ++testsPassed;
    }
    else {
        ++testsFailed;
        std::cout << "FAIL: " << text << " (" << file << ":" << line << ")\n";
    }
}

template <typename A, typename B>
inline void checkEq(const A& a, const B& b, const char* textA, const char* textB, const char* file, int line) {
    if (a == b) {
        ++testsPassed;
    }
    else {
        ++testsFailed;
        std::cout << "FAIL: " << textA << " == " << textB
            << " -> got [" << a << "] vs [" << b << "]"
            << " (" << file << ":" << line << ")\n";
    }
}

#define CHECK(cond) check((cond), #cond, __FILE__, __LINE__)
#define CHECK_EQ(a, b) checkEq((a), (b), #a, #b, __FILE__, __LINE__)

inline int testSummary(const std::string& suiteName) {
    std::cout << suiteName << ": " << testsPassed << " passed, " << testsFailed << " failed\n";
    return testsFailed == 0 ? 0 : 1;
}