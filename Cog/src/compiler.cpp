#include <compiler.hpp>

namespace cg {


	Compiler::Compiler(CompileConfig& config) {
		path = config.path;
		source = config.source;
	}

	// compile the source code into a program
	void Compiler::compile() {

		// 1. tokenize the source code
		Lexer lexer = { path, source };
		LexerResult lexerResult = lexer.genTokens();

		if (lexerResult.err) {
			std::cout << lexerResult.err.ToString() << std::endl;
			return;
		}
		m_tokenArray = lexerResult.tokenArray;

		// 2. parse the generated token array.
		SyntaxTree syntaxTree = { m_tokenArray };
		Parser parser = { syntaxTree };
		std::vector<Err> parseErrors = parser.parse();

		if (!parseErrors.empty()) {
			for (auto& err : parseErrors) {
				std::cout << err.ToString() << std::endl;
			}
			return;
		}
		std::cout << syntaxTree.ToString(source) << std::endl;

		// 3. traverse syntax tree and emit byte code
		// ...
	}

} // cg


/*

	// create program create configuration
	cg::CompileConfig cfg = {};
	cfg.path = "test.cg";
	cfg.source = cg::readF("test.cg");

	// compile program
	cg::Compiler compiler(cfg);
	compiler.compile();
*/