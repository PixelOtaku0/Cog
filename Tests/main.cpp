#include <Cog/Cog.hpp>

int main() {

    auto pos = cg::Position(0, 0, 0, 0);

    auto err = cg::Err(pos, cg::Err::Type::IllegalCharErr, "'a' is an invalid character");

    std::cout << err.ToString() << std::endl;

    return 0;
}