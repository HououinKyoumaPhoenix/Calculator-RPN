#include "main.hpp"

using Token_t = std::variant<double, std::string>;

// Parse number
bool ParseDouble(std::string_view sv, double& out){
    if (sv.empty()) return false;

    if (sv.front() == '+') {
        sv.remove_prefix(1);

        if (sv.empty()) return false;
    }

    const char* first = sv.data();
    const char* last = first + sv.size();

    double value{};

    auto [ptr, ec] = std::from_chars(first, last, value);

    if (ec != std::errc{} || ptr != last) return false;

    out = value;
    return true;
}

bool IsOperator(std::string_view sv){
    return sv.size() == 1 &&
        (sv[0] == '+' ||
         sv[0] == '-' ||
         sv[0] == '*' ||
         sv[0] == '/' ||
         sv[0] == '(' ||
         sv[0] == ')');
}

int main(){
    std::vector<double> tokens_num;
    std::vector<std::string> tokens_znk;

    std::string line;

    // Input
    while (std::getline(std::cin, line) && !line.empty()) {
        std::istringstream iss(line);
        std::string token;

        while (iss >> token) {
            double d{};

            if (ParseDouble(token, d)) {
                tokens_num.push_back(d);
            } else if (IsOperator(token)) {
                tokens_znk.push_back(token);
            } else {
                std::cerr << "Invalid token: " << token << '\n';
            }
        }
    }

    for (const auto& token : tokens_num) { std::cout << token << ' '; }
    for (const auto& token : tokens_znk) { std::cout << token << ' '; }

    std::cout << '\n';

    std::vector<Token_t> result;
    result.reserve(tokens_num.size() + tokens_znk.size());

    for (const auto& num : tokens_num) { result.emplace_back(num); }
    for (const auto& op  : tokens_znk) { result.emplace_back(op); }

    // Print merged vector
    for (const auto& token : result) {
        std::visit([](const auto& value) {
            std::cout << value << ' ';
        }, token);
    }

    std::cout << '\n';

    return 0;
}