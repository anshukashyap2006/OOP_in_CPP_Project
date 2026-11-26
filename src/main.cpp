#include <iostream>
#include <string_view>

namespace {
constexpr std::string_view kAppTitle =
    "Post-Earthquake Multi-Agency Emergency Relief Logistics Hub (ERL-HUB)";
constexpr std::string_view kVersion = "v0.1.0-setup";
}  // namespace

int main() {
    std::cout << "====================================================================\n";
    std::cout << "  " << kAppTitle << "\n";
    std::cout << "  Build: " << kVersion << " | Standard: C++17\n";
    std::cout << "====================================================================\n";
    std::cout << "[INFO] ERL-HUB project workspace initialized successfully.\n";
    return 0;
}
