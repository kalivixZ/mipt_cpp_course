#include "text.h"

#include <cctype>
#include <algorithm>
namespace nano_edr {
std::string NormalizeLine(const std::string& initial_line) {
    std::string line_tolower;
    for (std::size_t i = 0; i < initial_line.size(); ++i) {
        char curr_char = initial_line[i];
        line_tolower += static_cast<char>(std::tolower(static_cast<unsigned char>(curr_char)));
    }
    return line_tolower;
}

bool LineEqual(const std::string& a, const std::string& b) {
    if (a.size() != b.size()) {
        return false;
    }
    return std::ranges::equal(a,b,[](auto&x,auto&y){
        return std::tolower(x) == std::tolower(y);
    });
}

bool LineContains(const std::string& a, const std::string& b) {
    if (b.empty()){
        return false;
    }
    const std::string a_normalize = NormalizeLine(a);
    const std::string b_normalize = NormalizeLine(b);
    return !std::ranges::search(a_normalize,b_normalize,[](const auto&x, const auto& y){
        return x==y;}).empty();
}

bool LineEndsWith(const std::string& a, const std::string& b) {
    const std::string a_normalize = NormalizeLine(a);
    const std::string b_normalize = NormalizeLine(b);
    return std::ranges::equal(a_normalize.rbegin(),a_normalize.rbegin() + b_normalize.size(),b_normalize.rbegin(),b_normalize.rend(),[](const auto& x,const auto& y){
        return x==y;});
}
}  // namespace nano_edr
