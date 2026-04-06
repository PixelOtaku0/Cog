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


    return 0;
}

/*

    else {
        std::cout << "Tokens[" << result.tokenArray.size() << "] = {\n";

        for (u64 i = 0; i < result.tokenArray.size(); i++) {

            // display the type
            std::cout << "    [" << cg::Token::TypeToStr(result.tokenArray[i].type) << "]: ";

            switch (result.tokenArray[i].type) {
            case cg::Token::Type::INT: std::cout << "\033[1;36m"; break;
            case cg::Token::Type::FLOAT: std::cout << "\033[1;32m"; break;
            case cg::Token::Type::STRING: std::cout << "\033[1;33m"; break;
            case cg::Token::Type::KEYWORD: std::cout << "\033[1;35m"; break;
            default: break;
            }

            // display the value
            std::cout << result.tokenArray[i].value << "\033[0m" << std::endl;
        }
        std::cout << "]\n";
    }
*/