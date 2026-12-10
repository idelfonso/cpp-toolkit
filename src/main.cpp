#include <iostream>

#include "cpptoolkit/string_utils.hpp"

int main() {
    const auto fields = cpptoolkit::split("  cpp , toolkit ,  demo ", ',');

    std::vector<std::string> cleaned;
    cleaned.reserve(fields.size());
    for (const auto& field : fields) {
        cleaned.emplace_back(cpptoolkit::trim(field));
    }

    std::cout << cpptoolkit::join(cleaned, " | ") << '\n';
    return 0;
}
