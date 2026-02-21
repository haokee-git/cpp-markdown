#pragma once

#include <iostream>
#include <string>

namespace tf {

static int passed = 0;
static int failed = 0;

static void check(const std::string& name,
                  const std::string& actual,
                  const std::string& expected) {
  if (actual == expected) {
    std::cout << "  [PASS] " << name << std::endl;
    ++passed;
  } else {
    std::cout << "  [FAIL] " << name << std::endl;
    std::cout << "    Expected: " << expected << std::endl;
    std::cout << "    Actual:   " << actual << std::endl;
    ++failed;
  }
}

static void summary() {
  std::cout << "\n========== Results ==========" << std::endl;
  std::cout << "Passed: " << passed << std::endl;
  std::cout << "Failed: " << failed << std::endl;
  std::cout << "Total:  " << (passed + failed) << std::endl;
}

} // namespace tf
