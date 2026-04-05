#include <Cog/Cog.hpp>

int main() {

    str IN = cg::readF("test.cg");

    cg::Lexer lexer("stdin", IN);
    cg::LexerResult result = lexer.genTokens();

    if (result.err) {
        std::cout << result.err.ToString() << std::endl;
    }
    else {
        std::cout << "Tokens[" << result.tokenArray.size() << "]:\n";
        for (u64 i = 0; i < result.tokenArray.size(); i++) {
            std::cout << result.tokenArray[i].value << std::endl;
        }
    }


    return 0;
}