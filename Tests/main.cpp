#include <Cog/Cog.hpp>

int main() {

    str IN = cg::readF("test.cg");

    cg::Lexer lexer("stdin", IN);
    cg::LexerResult result = lexer.genTokens();

    if (result.err) {
        std::cout << result.err.ToString() << std::endl;
        return -1;
    }

    cg::Parser parser(result.tokenArray);
    auto [AST, err] = parser.parse();

    if (!err) std::cout << "\n" << AST.ToString(IN) << std::endl;


    return 0;
}