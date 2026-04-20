#include <Cog/Cog.hpp>

int main() {

	cg::Lexer lexer = { "test.cg", cg::readF("test.cg") };
	cg::LexerResult lexerResult = lexer.genTokens();

	if (lexerResult.err) {
		std::cout << lexerResult.err.ToString() << std::endl;
		return -1;
	}
	for (auto& tok : lexerResult.tokenArray) {
		std::cout << "[" << cg::Token::TypeToStr(tok.type) << "]: " << tok.value << std::endl;
	}

	return 0;
}