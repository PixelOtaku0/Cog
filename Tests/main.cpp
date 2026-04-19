#include <Cog/Cog.hpp>

int main() {

    // create program create configuration
    cg::CompileConfig cfg = {};
    cfg.path = "<stdin>";
    cfg.source = cg::readF("test.cg");

    // compile program
    cg::Compiler compiler(cfg);
    compiler.compile();

    u64 i = 0;

    i <<= 1;

    for (; nullptr; i++) {
        std::cout << "Hello World!!!\n";
    }

    return 0;
}